// T2 Recomp - entry point: window, input, audio, frame loop.
#include "OverlayMenus.hpp"
#include "Log.hpp"
#include "lang.hpp"
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <mutex>
using namespace t2; namespace fs=std::filesystem;
struct Args { fs::path rom,data; bool windowed=false,fullscreen=false; std::string preset,aspect,card; int stage=0; int testFrames=0,testMenu=0; fs::path shot; };
static Args Parse(int c,char**v){ Args a; auto next=[&](int&i){return i+1<c?std::string(v[++i]):std::string();}; auto u8=[](const std::string&s){return fs::path(std::u8string(s.begin(),s.end()));};
	for(int i=1;i<c;i++){const std::string s=v[i]; if(s=="--rom")a.rom=u8(next(i));else if(s=="--data")a.data=u8(next(i));else if(s=="--windowed")a.windowed=true;else if(s=="--fullscreen")a.fullscreen=true;else if(s=="--preset")a.preset=next(i);else if(s=="--aspect")a.aspect=next(i);else if(s=="--card")a.card=next(i);else if(s=="--stage")a.stage=std::atoi(next(i).c_str());else if(s=="--test-ticks")a.testFrames=std::atoi(next(i).c_str());else if(s=="--test-menu")a.testMenu=std::atoi(next(i).c_str());else if(s=="--test-shot")a.shot=u8(next(i));else if(s[0]!='-')a.rom=u8(s);} return a; }
static std::string U8(const fs::path&p){auto s=p.u8string();return {s.begin(),s.end()};}
static fs::path FindRom(const Args&a,const fs::path& base,const fs::path& data){ std::error_code ec; if(!a.rom.empty())return a.rom; for(auto&d:{data,base,base/"roms"})for(const char*n:{"term2.zip","term2"})if(fs::exists(d/n,ec))return d/n; return {}; }
// Mean brightness 0..1 of what the player is about to see; drives the anti-flash guard.
static float MeanLuma(const Frame&f){ uint64_t s=0;int n=0;for(int y=0;y<f.height;y+=4)for(int x=0;x<f.width;x+=4){const uint16_t c=f.pal[f.pix[size_t(y)*Frame::MaxW+size_t(x)]&0xfff];s+=(c>>10&31)*54+(c>>5&31)*183+(c&31)*19;n++;}return n?float(s)/float(n)/(31*256):0; }

// Exit codes that recomplauncher.json explains to the player. Keep the two in step.
enum Exit { ExitError=1, ExitRom=20, ExitGraphics=22 };
static bool EnvIs(const char*n,const char*v){const char*e=std::getenv(n);return e&&std::string(e)==v;}

int main(int argc,char**argv){
	const Args args=Parse(argc,argv); const bool launcher=EnvIs("RECOMPLAUNCHER","1");   // the launcher shows the message that goes with the exit code, so no message box of our own
	auto fail=[&](int code,const std::string&m){SDL_Log("%s",m.c_str());if(!launcher)SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR,"T2 Recomp",m.c_str(),nullptr);return code;};
	SDL_SetHint(SDL_HINT_MOUSE_FOCUS_CLICKTHROUGH,"1"); SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,"1");   // until the window first gets the focus: Windows may start us without it
	 if(!SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO|SDL_INIT_GAMEPAD))return fail(ExitError,std::string("SDL does not start: ")+SDL_GetError());
	const char* bp=SDL_GetBasePath(); const std::string bs=bp?bp:"";const fs::path base=fs::path(std::u8string(bs.begin(),bs.end())),envData=std::getenv("RECOMPLAUNCHER_DATA")?fs::path(std::getenv("RECOMPLAUNCHER_DATA")):fs::path(),data=!args.data.empty()?args.data:!envData.empty()?envData:base; std::error_code ec;fs::create_directories(data,ec);
	OpenLog(data);SDL_Log("T2 Recomp %s (%s)",T2_VERSION,recomp_available?"recompiled":"interpreter");if(data!=base)fs::create_directories(data/"hd",ec);
	auto cfgR=Config::Load(data/"config.json");Config cfg=cfgR.value_or(Config{});g_dutch=cfg.game.dutch;std::string note=cfgR?"":tr("config.json could not be read; using the default settings.","config.json was onleesbaar; standaardinstellingen gebruikt.");
	fs::path rom=FindRom(args,base,data);
	if(rom.empty()){ // first start: let the player point at their own ROM set
		struct Pick{std::string path;bool done=false;}pk;static const SDL_DialogFileFilter flt[]={{"Terminator 2 ROM set (term2.zip)","zip"}};SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION,"T2 Recomp",tr("Next, choose your own Terminator 2 ROM set (revision LA4, term2.zip).\nThe file is not changed.","Kies hierna je eigen Terminator 2 ROM-set (revisie LA4, term2.zip).\nHet bestand wordt niet aangepast."),nullptr);
		SDL_ShowOpenFileDialog([](void*u,const char*const*f,int){auto*p=static_cast<Pick*>(u);if(f&&*f)p->path=*f;p->done=true;},&pk,nullptr,flt,1,nullptr,false);while(!pk.done){SDL_Event ev;SDL_WaitEventTimeout(&ev,50);} if(pk.path.empty())return 0;rom=fs::path(std::u8string(pk.path.begin(),pk.path.end())); }
	std::string err;RomSet rs=load_romset(U8(rom),err);if(!err.empty())return fail(ExitRom,err); if(args.rom.empty()&&rom.parent_path()!=data&&rom.parent_path()!=base&&rom.parent_path()!=base/"roms")fs::copy_file(rom,data/"term2.zip",ec);
	if(args.preset=="purist")cfg.gfx=GraphicsConfig::Make(Preset::Purist1991);if(args.preset=="modern")cfg.gfx=GraphicsConfig::Make(Preset::UltraModern);if(args.aspect=="4:3")cfg.gfx.aspect=AspectMode::Arcade4x3;if(args.aspect=="16:9")cfg.gfx.aspect=AspectMode::Wide16x9;if(args.aspect=="21:9")cfg.gfx.aspect=AspectMode::Ultra21x9;
	// Full screen for this run only (option or Big Picture mode): the player's own choice stays in config.json until they change it in the game.
	const bool ownFs=cfg.input.fullscreen;bool forcedFs=args.fullscreen||args.windowed||EnvIs("RECOMPLAUNCHER_MODE","bigpicture");if(forcedFs)cfg.input.fullscreen=!args.windowed;
	SDL_Window* win=SDL_CreateWindow("T2 Recomp",1280,720,SDL_WINDOW_RESIZABLE|SDL_WINDOW_HIGH_PIXEL_DENSITY|(cfg.input.fullscreen?SDL_WINDOW_FULLSCREEN:0));if(!win)return fail(ExitGraphics,SDL_GetError()); SDL_HideCursor();
	IMGUI_CHECKVERSION();ImGui::CreateContext();auto&io=ImGui::GetIO();io.IniFilename=nullptr;io.ConfigFlags|=ImGuiConfigFlags_NoMouseCursorChange;LoadFonts();ApplyStyle(SDL_GetWindowDisplayScale(win));ImGui_ImplSDL3_InitForD3D(win);ImGui_ImplSDL3_SetGamepadMode(ImGui_ImplSDL3_GamepadMode_AutoAll);
	auto hw=std::make_unique<YUnit>(rs);const std::vector<uint8_t> gfxRom=hw->gfx;std::unique_ptr<Renderer> r;int W,H;SDL_GetWindowSizeInPixels(win,&W,&H);
	try{r=std::make_unique<Renderer>(SDL_GetPointerProperty(SDL_GetWindowProperties(win),SDL_PROP_WINDOW_WIN32_HWND_POINTER,nullptr),W,H,gfxRom,base,data,args.card.empty()?cfg.game.graphicsCard:args.card);}catch(const std::exception&e){return fail(ExitGraphics,e.what());}
	SDL_Log("window %dx%d, full screen %d, vsync %d, limit %d, aspect %d, glow %d, render scale %.2f, hdr %d",W,H,cfg.input.fullscreen,cfg.gfx.vsync,cfg.gfx.fpsLimit,int(cfg.gfx.aspect),cfg.gfx.bloom,double(cfg.gfx.renderScale),int(cfg.gfx.hdr));
	const SDL_AudioSpec spec{SDL_AUDIO_F32,2,55930};SDL_AudioStream* au=SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,&spec,nullptr,nullptr);if(au)SDL_ResumeAudioStreamDevice(au);
	EngineLoop eng(std::move(hw),data/"nvram.bin");eng.SetGraphics(cfg.gfx);eng.SetFreePlay(cfg.game.freePlay);eng.Start();if(args.stage)eng.JumpToStage(std::clamp(args.stage,1,7));
	const uint64_t tick0=eng.ticks;UiState ui;SceneBuilder scene;PadInput in;std::array<float,2> mx{0.5f,0.5f},my{0.5f,0.5f};std::array<SDL_MouseID,2> dev{};std::array<float,2> muzzle{};bool paused=false,p2seen=false,relative=false;float base_=0.05f,gain=1;std::vector<SpriteInstance> inst;
	Guns guns;Outputs tcp;tcp.recoil=eng.recoil;Music music(data);music.Refresh(cfg.music);
	// The cabinet's test menu only knows a switch, two start buttons and a trigger. Key presses become short pushes of those.
	struct Push{int n=0;double until=0;bool on=false;bool operator()(double t){if(t>=until){if(on){on=false;until=t+0.13;}else if(n){n--;on=true;until=t+0.1;}}return on;}};std::array<Push,3> push{};bool wasService=false;
	Pads pads;for(auto&d:{base,data})pads.AddMappings(d/"gamecontrollerdb.txt"); std::array<GunInput,2> mouseGun{};std::array<bool,2> mouseStart{};std::array<double,2> padAim{-9,-9},buzz{};std::array<bool,2> padLast{};bool wasOpen=false,unsaved=false;std::function<void()> picked;double navNext=0;int navDir=0;
	auto now=[]{return double(SDL_GetTicksNS())*1e-9;};pads.Update(now(),cfg.input.deadZone);pads.news.clear();   // a controller that is already on works from the first frame
	{const auto* p=pads.ForPlayer(0,cfg.input.padPlayer);const auto& b=cfg.input.binds;const bool fp=cfg.game.freePlay;
	 if(!note.empty())ui.Say(note,now());
	 else if(p)ui.Say(Pads::Name(p)+tr(": player 1    ",": speler 1    ")+(fp?"":pads.ButtonNames(b[PadCoin])+tr(": coin    ",": munt    "))+pads.ButtonNames(b[PadStart])+tr(": play    ",": spelen    ")+pads.ButtonNames(b[PadMenu])+tr(" or F1: settings"," of F1: instellingen"),now());
	 else ui.Say(fp?tr("1: play    F1: settings","1: spelen    F1: instellingen"):tr("5: coin    1: play    F1: settings","5: munt    1: spelen    F1: instellingen"),now());}
	double last=now(),fpsT=last;int fpsN=0,frames=0;
	auto setFs=[&](bool f){forcedFs=false;cfg.input.fullscreen=f;SDL_SetWindowFullscreen(win,f);ui.dirty=true;}; auto saveCfg=[&]{Config c=cfg;if(forcedFs)c.input.fullscreen=ownFs;if(auto s=c.Save(data/"config.json");!s)ui.Say(tr("Saving failed: ","Opslaan mislukt: ")+s.error(),now());unsaved=false;};
	auto aimX=[&](float v){const float e=float(AimColumns(cfg.gfx))/400;return std::clamp(v,-e,1+e);};
	auto toGame=[&](float px,float py,float&x,float&y){const ViewRect v=ComputeView(W,H,cfg.gfx);const float m=float(ExtraColumns(cfg.gfx.aspect));x=aimX(((px-v.x)/v.w*(404+2*m)-m-4)/400);y=std::clamp((py-v.y)/v.h*255/254,0.f,1.f);};
	try{ while(!ui.quit){
		MenuInput mi;bool enter=false;SDL_Event ev;while(SDL_PollEvent(&ev)){ ImGui_ImplSDL3_ProcessEvent(&ev);const float dens=SDL_GetWindowPixelDensity(win);
			switch(ev.type){case SDL_EVENT_QUIT:ui.quit=true;break;
			case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:SDL_GetWindowSizeInPixels(win,&W,&H);r->Resize(W,H);break;
			case SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED:ApplyStyle(SDL_GetWindowDisplayScale(win));break;
			case SDL_EVENT_WINDOW_FOCUS_GAINED:SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS,"0");break;   // from now on a controller only counts while the game is in front
			case SDL_EVENT_GAMEPAD_ADDED:case SDL_EVENT_GAMEPAD_REMOVED:pads.Rescan();break;
			case SDL_EVENT_MOUSE_MOTION:if(relative){int g=ev.motion.which==dev[0]?0:ev.motion.which==dev[1]?1:-1;if(g<0){g=!dev[0]?0:!dev[1]?1:-1;if(g>=0)dev[size_t(g)]=ev.motion.which;}if(g>=0){const ViewRect v=ComputeView(W,H,cfg.gfx);mx[size_t(g)]=aimX(mx[size_t(g)]+ev.motion.xrel*dens/v.h*0.75f);my[size_t(g)]=std::clamp(my[size_t(g)]+ev.motion.yrel*dens/v.h,0.f,1.f);}}else if(!(cfg.input.padPlayer==0&&now()-padAim[0]<1&&std::abs(ev.motion.xrel)+std::abs(ev.motion.yrel)<4))toGame(ev.motion.x*dens,ev.motion.y*dens,mx[0],my[0]);break;   // a nudged desk does not steal the aim from the controller
			case SDL_EVENT_MOUSE_BUTTON_DOWN:case SDL_EVENT_MOUSE_BUTTON_UP:{const int g=relative&&ev.button.which==dev[1]&&dev[1]?1:0;const bool dn=ev.button.down&&!ui.AnyOpen();if(ev.button.button==SDL_BUTTON_LEFT){mouseGun[size_t(g)].trigger=dn;if(dn)padLast[size_t(g)]=false;}if(ev.button.button==SDL_BUTTON_RIGHT)mouseGun[size_t(g)].bomb=dn;if(ev.button.button==SDL_BUTTON_MIDDLE)mouseStart[size_t(g)]=dn;break;}
			case SDL_EVENT_MOUSE_WHEEL:if(ui.service&&!ui.AnyOpen()){if(ev.wheel.y>0)mi.up++;else if(ev.wheel.y<0)mi.down++;}break;
			case SDL_EVENT_KEY_DOWN:
				if(guns.SetupPlayer()>=0){if(ev.key.key==SDLK_ESCAPE||ev.key.key==SDLK_F1)guns.CancelSetup();else if(!ev.key.repeat&&(ev.key.key==SDLK_RETURN||ev.key.key==SDLK_SPACE))enter=true;break;}
				if((ui.menu||ui.service)&&!ui.scanner)switch(ev.key.key){case SDLK_UP:mi.up++;break;case SDLK_DOWN:mi.down++;break;case SDLK_LEFT:mi.left++;break;case SDLK_RIGHT:mi.right++;break;case SDLK_RETURN:if(!ev.key.repeat&&!(ev.key.mod&SDL_KMOD_ALT))mi.ok++;break;case SDLK_SPACE:if(!ev.key.repeat)mi.ok++;break;case SDLK_TAB:if(ev.key.mod&SDL_KMOD_SHIFT)mi.prevTab++;else mi.nextTab++;break;case SDLK_PAGEUP:mi.prevTab++;break;case SDLK_PAGEDOWN:mi.nextTab++;break;default:break;}
				if(ev.key.repeat)break;switch(ev.key.key){case SDLK_F1:case SDLK_ESCAPE:if(ui.service&&!ui.AnyOpen()&&ev.key.key==SDLK_ESCAPE)ui.service=false;else if(ui.bindAction>=0)ui.bindAction=-1;else if(ui.scanner)ui.scanner=false;else{ui.menu=!ui.menu;ui.reveal=true;}break;case SDLK_F2:cfg.gfx=GraphicsConfig::Make(Preset::Purist1991);ui.dirty=true;ui.Say(tr("Purist 1991","Puristisch 1991"),now());break;case SDLK_F3:{const auto h=cfg.gfx.hdr;cfg.gfx=GraphicsConfig::Make(Preset::UltraModern);cfg.gfx.hdr=h;ui.dirty=true;ui.Say("Ultra modern",now());break;}case SDLK_F5:ui.reloadShaders=true;break;case SDLK_F10:if(ui.AnyOpen()){ui.menu=ui.scanner=false;ui.service=true;}else ui.service=!ui.service;break;case SDLK_F9:ui.overlay=!ui.overlay;break;case SDLK_F11:ui.toggleFullscreen=true;break;case SDLK_RETURN:if(ev.key.mod&SDL_KMOD_ALT)ui.toggleFullscreen=true;break;case SDLK_P:if(!ui.AnyOpen()){paused=!paused;}break;default:break;}break;
			default:break;} }
		if(SDL_GetWindowFlags(win)&SDL_WINDOW_MINIMIZED){SDL_Delay(30);eng.Poll();eng.TakeAudio();if(!ui.quit)continue;}
		if(ui.toggleFullscreen){ui.toggleFullscreen=false;setFs(!cfg.input.fullscreen);} if(ui.reloadShaders){ui.reloadShaders=false;std::string l;r->ReloadShaders(l);ui.Say(l,now());}
		const bool wantRel=cfg.input.twoMice&&!ui.AnyOpen();if(wantRel!=relative){relative=wantRel;dev={};SDL_SetWindowRelativeMouseMode(win,relative);} if(ui.AnyOpen())SDL_ShowCursor();else SDL_HideCursor();
		const double t=now();const float dt=float(std::min(t-last,0.1));last=t;
		guns.Update(t,cfg.input);if(guns.SetupPlayer()>=0){if(enter)guns.SkipStep(cfg.input);if(guns.Setup(cfg.input)||(enter&&guns.SetupPlayer()<0)){ui.dirty=true;ui.Say(tr("The gun is ready.","De gun is klaar voor gebruik."),t);}}
		pads.Skip(guns.Taken());pads.Update(t,cfg.input.deadZone);if(!pads.news.empty()){SDL_Log("%s",pads.news.c_str());ui.Say(pads.news,t);pads.news.clear();}
		{ // ---- controllers in the menu
			const uint32_t hit=guns.SetupPlayer()>=0?0:pads.Pressed(),wii=guns.SetupPlayer()>=0?0:guns.WiiPressed(),wh=guns.WiiHeld();const auto& b=cfg.input.binds;auto bit=[](SDL_GamepadButton q){return PadBit(q);};
			const uint32_t fixed=bit(SDL_GAMEPAD_BUTTON_SOUTH)|bit(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER)|bit(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER)|bit(SDL_GAMEPAD_BUTTON_DPAD_UP)|bit(SDL_GAMEPAD_BUTTON_DPAD_DOWN)|bit(SDL_GAMEPAD_BUTTON_DPAD_LEFT)|bit(SDL_GAMEPAD_BUTTON_DPAD_RIGHT);
			if(ui.bindAction>=0){if(hit){cfg.input.Bind(ui.bindAction,hit&(~hit+1));ui.bindAction=-1;ui.dirty=true;}}
			else if(ui.scanner){if((hit&(b[PadMenu]&~fixed))||((hit&bit(SDL_GAMEPAD_BUTTON_EAST))&&!ImGui::IsAnyItemActive()&&!ImGui::IsPopupOpen("",ImGuiPopupFlags_AnyPopup)))ui.scanner=false;}
			else if(ui.menu||ui.service){
				if(hit&bit(SDL_GAMEPAD_BUTTON_SOUTH))mi.ok++;if(hit&bit(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER))mi.prevTab++;if(hit&bit(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER))mi.nextTab++;
				if(wii&1u<<Wiimotes::A)mi.ok++;if(wii&1u<<Wiimotes::Minus)mi.prevTab++;if(wii&1u<<Wiimotes::Plus)mi.nextTab++;if(wii&(1u<<Wiimotes::Home|1u<<Wiimotes::B)&&(ui.menu||wii&1u<<Wiimotes::Home))mi.close=true;
				if(hit&((bit(SDL_GAMEPAD_BUTTON_EAST)|bit(SDL_GAMEPAD_BUTTON_START)|b[PadMenu])&~fixed))mi.close=true;
				const uint32_t h=pads.Held();const float sx=pads.StickX(),sy=pads.StickY();
				const int dir=wh&1u<<Wiimotes::Up?1:wh&1u<<Wiimotes::Down?2:wh&1u<<Wiimotes::Left?3:wh&1u<<Wiimotes::Right?4:h&bit(SDL_GAMEPAD_BUTTON_DPAD_UP)?1:h&bit(SDL_GAMEPAD_BUTTON_DPAD_DOWN)?2:h&bit(SDL_GAMEPAD_BUTTON_DPAD_LEFT)?3:h&bit(SDL_GAMEPAD_BUTTON_DPAD_RIGHT)?4:std::max(std::abs(sx),std::abs(sy))<0.5f?0:std::abs(sy)>std::abs(sx)?(sy<0?1:2):(sx<0?3:4);
				if(dir&&(dir!=navDir||t>=navNext)){(dir==1?mi.up:dir==2?mi.down:dir==3?mi.left:mi.right)++;navNext=t+(dir!=navDir?0.4:0.09);}navDir=dir;
				if(ui.service&&!ui.AnyOpen()&&mi.close){ui.service=false;mi.close=false;pads.BlockHeld();guns.Block();} }
			else if(hit&b[PadMenu]||wii&1u<<Wiimotes::Home){ui.menu=true;ui.reveal=true;pads.BlockHeld();}
		}
		if(ui.AnyOpen()!=wasOpen){wasOpen=!wasOpen;pads.BlockHeld();guns.Block();mouseGun={};mouseStart={};if(!wasOpen){ui.bindAction=-1;guns.CancelSetup();if(unsaved)saveCfg();}}
		const bool play=!ui.AnyOpen();const bool* k=SDL_GetKeyboardState(nullptr);auto key=[&](SDL_Scancode s){return play&&k[s];};
		in.coin={key(SDL_SCANCODE_5),key(SDL_SCANCODE_6)};in.start={key(SDL_SCANCODE_1)||mouseStart[0],key(SDL_SCANCODE_2)||mouseStart[1]};in.service=key(SDL_SCANCODE_9);
		if(eng.testMenuDone.exchange(false))ui.service=false;if(ui.service!=wasService){wasService=ui.service;push={};pads.BlockHeld();guns.Block();mouseGun={};eng.testMenuDone=false;}in.test=ui.service;
		for(size_t g=0;g<2;g++){ // ---- mouse and controller work side by side; the first controller joins player 1 unless set otherwise
			in.gun[g].trigger=mouseGun[g].trigger;in.gun[g].bomb=mouseGun[g].bomb;const auto* p=play?pads.ForPlayer(int(g),cfg.input.padPlayer):nullptr;if(!p)continue;const auto& b=cfg.input.binds;
			const float m=std::hypot(p->x,p->y),speed=float(cfg.input.padSpeed)/5*dt;if(m>0){mx[g]=aimX(mx[g]+p->x*m*speed*1.4f);my[g]=std::clamp(my[g]+p->y*m*speed*1.6f,0.f,1.f);padAim[g]=t;}
			const bool fire=Pads::Down(p,b[PadFire]);if(fire)padLast[g]=true;in.gun[g].trigger|=fire;in.gun[g].bomb|=Pads::Down(p,b[PadBomb]);in.start[g]|=Pads::Down(p,b[PadStart]);in.coin[g]|=Pads::Down(p,b[PadCoin]);
			if(cfg.input.rumble&&!guns.For(int(g)).on&&padLast[g]&&in.gun[g].trigger&&eng.recoil[g]&&t-buzz[g]>0.05){pads.Rumble(p);buzz[g]=t;} }
		for(size_t g=0;g<2&&play;g++){const auto& o=guns.For(int(g));if(!o.on)continue;if(o.moved){toGame(o.x*float(W),o.y*float(H),mx[g],my[g]);padAim[g]=t;}in.gun[g].trigger|=o.fire;in.gun[g].bomb|=o.bomb;in.start[g]|=o.start;in.coin[g]|=o.coin;if(cfg.input.rumble&&o.fire&&eng.recoil[g]&&t-buzz[g]>0.05){guns.Kick(int(g));buzz[g]=t;}}
		if(ui.service){ // everyone may steer the test menu; the mouse works as both guns
			const int want[3]={mi.up,mi.down,mi.ok};bool on[3];for(int i=0;i<3;i++){push[size_t(i)].n=std::min(2,push[size_t(i)].n+want[i]);on[i]=play&&push[size_t(i)](t);}
			const bool tr=in.gun[0].trigger||in.gun[1].trigger||on[2];in.start={in.start[0]||on[0],in.start[1]||on[1]};in.coin={};in.gun[0].trigger=tr;if(!pads.ForPlayer(1,cfg.input.padPlayer)&&!guns.For(1).on&&!relative){in.gun[1].trigger=tr;mx[1]=mx[0];my[1]=my[0];} }
		for(size_t g=0;g<2;g++){in.gun[g].x=mx[g]=aimX(mx[g]);in.gun[g].y=my[g];} eng.SetInput(in);
		const bool halted=paused||(ui.AnyOpen()&&cfg.game.pauseInMenu);eng.SetPaused(halted);tcp.Enable(cfg.input.outputs);tcp.quiet=halted||ui.service;
		if(ui.pickFile>=0){ // ---- choosing music: the dialog answers later, possibly from another thread
			struct Pick{int slot;bool film;};auto* q=new Pick{ui.pickFile,cfg.music.source==MusicSource::Soundtrack};ui.pickFile=-1;
			static std::mutex pm;static std::vector<std::pair<Pick,std::string>> done;picked=[&]{std::scoped_lock l(pm);auto v=std::move(done);done.clear();for(auto&[w,path]:v){auto& set=w.film?cfg.music.soundtrack:cfg.music.genesis;if(w.slot==MusicSlots){set.folder=path;set.files={};}else set.files[size_t(w.slot)]=path;ui.dirty=true;}};
			auto cb=[](void*u,const char*const*f,int){std::unique_ptr<Pick> w(static_cast<Pick*>(u));if(f&&*f){std::scoped_lock l(pm);done.push_back({*w,*f});}};static const SDL_DialogFileFilter flt[]={{"mp3, flac, wav","mp3;flac;wav"}};static std::string at;at=ToUtf8(music.FolderPath(cfg.music));
			if(q->slot==MusicSlots)SDL_ShowOpenFolderDialog(cb,q,win,at.c_str(),false);else SDL_ShowOpenFileDialog(cb,q,win,flt,1,at.c_str(),false); }
		if(picked)picked();
		if(ui.dirty){music.Refresh(cfg.music);ui.dirty=false;unsaved=true;g_dutch=cfg.game.dutch;eng.SetGraphics(cfg.gfx);eng.SetFreePlay(cfg.game.freePlay);} if(unsaved&&!ui.AnyOpen())saveCfg();
		auto sn=eng.Poll();for(auto&f:sn.fresh){scene.Push(f);const float L=MeanLuma(*f);base_+=(std::min(L,base_+0.12f)-base_)*0.06f;float want=1;if(cfg.gfx.flash!=FlashMode::Original&&L>base_+0.14f){want=(base_+0.14f)/L;if(cfg.gfx.flash==FlashMode::Reduced)want=std::max(want,0.45f);}gain=want<gain?want:gain+(want-gain)*0.35f;}
		int alive=0;eng.WithMachine([&](YUnit&,YUnitMemoryBridge&m){for(int i=0;i<2;i++){const int l=m.Read<uint16_t>(map::Player[size_t(i)]+map::player::Energy).value_or(0);tcp.life[i]=l;if(l)alive|=1<<i;}});
		eng.SetOwnMusic(music.Slots());music.Update(eng.musicSlot,halted||ui.service,cfg.input.mute?0:cfg.music.volume,dt);if(!music.problem.empty()){ui.Say(music.problem,t);music.problem.clear();}p2seen=alive&2;
		auto sp=scene.Build(sn.simStalled?1.f:sn.alpha,cfg.gfx);inst.assign(sp.begin(),sp.end());if(cfg.gfx.hdSprites&&r->HdCount())for(auto&s:inst)r->ResolveHd(s);
		for(size_t g=0;g<2;g++)muzzle[g]=cfg.gfx.flash==FlashMode::MuzzleOnly&&eng.recoil[g]?1.f:muzzle[g]*std::exp(-dt*28);
		if(ui.exportSprites&&scene.Current()){ui.exportSprites=false;ui.Say(std::to_string(r->ExportSprites(*scene.Current(),FindImages(rs,gfxRom.size())))+tr(" sprites written to hd_export"," sprites geschreven naar hd_export"),now());}
		{const auto nav=ImGuiConfigFlags_NavEnableGamepad|ImGuiConfigFlags_NavEnableKeyboard;if(ui.scanner)io.ConfigFlags|=nav;else io.ConfigFlags&=~nav;}
		r->BeginUi();ImGui_ImplSDL3_NewFrame();ImGui::NewFrame();DrawMenu(cfg,eng,*r,pads,guns,tcp,music,ui,mi);DrawGunSetup(guns);DrawScanner(eng,ui);DrawStatus(eng,*r,ui,now());ImGui::Render();
		RenderInput ri{scene.Current(),inst,&cfg.gfx,{},gain,float(t),!sn.fresh.empty(),cfg.gfx.hudEdges&&ExtraColumns(cfg.gfx.aspect)>0&&scene.HudPanels(),scene.BackdropColour()};const bool show=cfg.gfx.crosshair!=Crosshair::GameSprite&&cfg.gfx.crosshair!=Crosshair::Hidden;ri.cross[0]={mx[0],my[0],show&&!ui.AnyOpen(),(alive&1)?muzzle[0]:0};ri.cross[1]={mx[1],my[1],show&&p2seen&&!ui.AnyOpen(),p2seen?muzzle[1]:0};r->Render(ri);
		if(au){auto a=eng.TakeAudio();SDL_SetAudioStreamGain(au,cfg.input.mute?0:cfg.input.volume);const int q=SDL_GetAudioStreamQueued(au)/8;if(q<9000&&!a.empty())SDL_PutAudioStreamData(au,a.data(),int(a.size()*4));SDL_SetAudioStreamFrequencyRatio(au,std::clamp(1.f+float(q-2800)*2e-6f,0.99f,1.01f));}else eng.TakeAudio();
		fpsN++;if(t-fpsT>=0.5){ui.fps=fpsN/(t-fpsT);fpsN=0;fpsT=t;} if(cfg.gfx.fpsLimit>0){const double left=1.0/cfg.gfx.fpsLimit-(now()-t);if(left>0)SDL_DelayPrecise(Uint64(left*1e9));}
		if(args.testFrames&&int64_t(eng.ticks-tick0)>=args.testFrames){if(!frames){if(args.testMenu&3){ui.menu=true;ui.tab=args.testMenu&1?TabCheats:TabPicture;}ui.exportSprites=args.testMenu&4;}if(++frames<10)continue;if(!args.shot.empty()){const bool ok=r->Screenshot(args.shot);auto tf=args.shot;tf+=".txt";if(FILE*o=std::fopen(U8(tf).c_str(),"w")){const Frame*f=scene.Current();std::fprintf(o,"shot %d fps %.1f sim %.2f ms gpu %s\nframe %d luma %.4f sprites %zu recompiled %d gain %.2f\nhd files %d replaced %d\n",ok,ui.fps,eng.simMs.load(),r->AdapterName().c_str(),f?int(f->number):-1,f?double(MeanLuma(*f)):0.0,inst.size(),recomp_available,double(gain),r->HdCount(),int(std::ranges::count_if(inst,[](auto&q){return q.hd>=0;})));std::fclose(o);}}break;}
	} }catch(const std::exception&e){eng.Stop();return fail(ExitGraphics,e.what());}
	tcp.Enable(false);music.Close();guns.Close();eng.Stop();if(!args.testFrames)saveCfg();r.reset();ImGui_ImplSDL3_Shutdown();ImGui::DestroyContext();SDL_DestroyAudioStream(au);SDL_DestroyWindow(win);SDL_Quit();return 0;
}
