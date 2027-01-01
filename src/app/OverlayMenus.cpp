// OverlayMenus.cpp - the settings menu (F1, ESC or the controller), the RAM scanner and the status line.
#include "OverlayMenus.hpp"
#include "imgui.h"
#include "lang.hpp"
#include <cfloat>
#include <cinttypes>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <vector>
namespace t2 {
static ImFont *regular=nullptr,*bold=nullptr;
void ApplyStyle(float k){
	ImGuiStyle s; ImGui::StyleColorsDark(&s); s.WindowRounding=6;s.FrameRounding=4;s.GrabRounding=4;s.TabRounding=4;s.WindowPadding={14,12};s.ItemSpacing={8,7};s.FramePadding={8,5};
	auto c=s.Colors;const ImVec4 red{0.78f,0.16f,0.12f,1},dim{0.36f,0.10f,0.09f,1};c[ImGuiCol_WindowBg]={0.05f,0.055f,0.065f,0.94f};c[ImGuiCol_TitleBgActive]=dim;c[ImGuiCol_CheckMark]={1,0.42f,0.32f,1};c[ImGuiCol_SliderGrab]=red;c[ImGuiCol_SliderGrabActive]={1,0.3f,0.22f,1};c[ImGuiCol_Button]=dim;c[ImGuiCol_ButtonHovered]=red;c[ImGuiCol_ButtonActive]={1,0.3f,0.22f,1};c[ImGuiCol_Header]=dim;c[ImGuiCol_HeaderHovered]=red;c[ImGuiCol_FrameBg]={0.19f,0.20f,0.23f,1};c[ImGuiCol_TableHeaderBg]={0.14f,0.15f,0.17f,1};c[ImGuiCol_FrameBgHovered]={0.3f,0.14f,0.13f,1};c[ImGuiCol_Tab]=dim;c[ImGuiCol_TabHovered]=red;c[ImGuiCol_TabSelected]=red;
	s.ScaleAllSizes(k); s.FontSizeBase=18; s.FontScaleDpi=k; ImGui::GetStyle()=s;
}
static void ScannerTab(EngineLoop& e){
	static int width=1,arg=0;static char label[32]="";static uint32_t addr=0x010A2400; static const RamWatch::Width W[]={RamWatch::Width::U8,RamWatch::Width::U16,RamWatch::Width::U32};
	ImGui::TextWrapped(tr("Start a scan, make something happen (get hit, for example) and filter on what changed. Repeat until few addresses are left.","Begin een scan, laat iets gebeuren (bijv. geraakt worden) en filter op wat er veranderde. Herhaal tot er weinig adressen overblijven."));
	ImGui::SetNextItemWidth(ImGui::GetFontSize()*6);ImGui::Combo(tr("width","breedte"),&width,"8-bit\0" "16-bit\0" "32-bit\0");ImGui::SameLine();
	e.WithMachine([&](YUnit&,YUnitMemoryBridge& m){ auto&w=e.watch;
		if(ImGui::Button(tr("New scan","Nieuwe scan")))w.Begin(m.Ram(),W[width]); if(w.Active()){ using F=RamWatch::Filter; auto b=[&](const char*n,F f){if(ImGui::Button(n))w.Narrow(m.Ram(),f,uint32_t(arg));ImGui::SameLine();}; b(tr("Decreased","Gedaald"),F::Decreased);b(tr("Increased","Gestegen"),F::Increased);b(tr("Changed","Veranderd"),F::Changed);b(tr("Unchanged","Gelijk"),F::Unchanged);ImGui::NewLine(); ImGui::SetNextItemWidth(ImGui::GetFontSize()*6);ImGui::InputInt(tr("value","waarde"),&arg);ImGui::SameLine();b(tr("Equals value","Is waarde"),F::EqualTo);b(tr("Decreased by","Daalde met"),F::DecreasedBy);ImGui::NewLine(); ImGui::Text(tr("%zu candidates","%zu kandidaten"),w.Hits().size());
			if(ImGui::BeginChild("hits",{0,ImGui::GetFontSize()*9},ImGuiChildFlags_Borders)){int k=0;for(uint32_t o:w.Hits()){if(++k>200){ImGui::TextDisabled(tr("(first 200)","(eerste 200)"));break;}ImGui::PushID(int(o));ImGui::Text("%08X  = %u",RamWatch::ToBitAddr(o),RamWatch::Get(m.Ram(),o,w.CurrentWidth()));ImGui::SameLine();if(ImGui::SmallButton(tr("Watch","Volg")))w.watches.push_back({RamWatch::ToBitAddr(o),w.CurrentWidth(),"",{}});ImGui::PopID();}}ImGui::EndChild(); }
		ImGui::SeparatorText(tr("Watch list","Volglijst")); ImGui::SetNextItemWidth(ImGui::GetFontSize()*7);ImGui::InputScalar("##a",ImGuiDataType_U32,&addr,nullptr,nullptr,"%08X",ImGuiInputTextFlags_CharsHexadecimal);ImGui::SameLine();ImGui::SetNextItemWidth(ImGui::GetFontSize()*9);ImGui::InputTextWithHint("##l",tr("name","naam"),label,32);ImGui::SameLine();if(ImGui::Button(tr("Add","Toevoegen"))){w.watches.push_back({addr&~7u,W[width],label,{}});label[0]=0;}
		for(size_t i=0;i<w.watches.size();i++){auto&t=w.watches[i];ImGui::PushID(int(i)+100000);const uint32_t off=(t.addr-map::RamBase)>>3;const bool ok=t.addr>=map::RamBase&&off+uint32_t(t.width)<=m.Ram().size();const uint32_t v=ok?RamWatch::Get(m.Ram(),off,t.width):0;bool fz=t.frozen.has_value();if(ImGui::Checkbox(tr("freeze","vast"),&fz)){if(fz)t.frozen=v;else t.frozen.reset();}ImGui::SameLine();ImGui::Text(ok?"%08X %-12s %u (0x%X)":tr("%08X %-12s outside RAM","%08X %-12s buiten RAM"),t.addr,t.label.c_str(),v,v);ImGui::SameLine();const bool del=ImGui::SmallButton("x");ImGui::PopID();if(del){w.watches.erase(w.watches.begin()+ptrdiff_t(i));break;}} });
}

void LoadFonts(){
	// Windows' own Segoe UI, like the rest of the system; the scalable font inside ImGui when it is missing (Wine).
	auto& io=ImGui::GetIO(); const char* win=std::getenv("WINDIR"); const std::filesystem::path dir=std::filesystem::path(win?win:"C:/Windows")/"Fonts"; std::error_code ec;
	auto load=[&](const char* f)->ImFont*{ const auto p=dir/f; if(!std::filesystem::exists(p,ec))return nullptr; ImFontConfig c; c.Flags|=ImFontFlags_NoLoadError; const auto u=p.u8string(); return io.Fonts->AddFontFromFileTTF(std::string(u.begin(),u.end()).c_str(),0,&c); };
	regular=load("segoeui.ttf"); if(!regular)regular=io.Fonts->AddFontDefaultVector(); bold=load("segoeuib.ttf"); if(!bold)bold=regular; io.FontDefault=regular;
}

namespace {
struct Row {
	std::string label,value,help; bool head=false,info=false,sub=false;
	std::function<void(int)> step;            // -1 / +1: previous or next value
	std::function<void()> press;              // actions; without it, OK means step(+1)
	float frac=-1; std::function<void(float)> set;   // sliders: 0..1
};
struct Rows {
	std::vector<Row> v; bool changed=false;
	void Head(const char* t){ Row r; r.label=t; r.head=true; v.push_back(std::move(r)); }
	void Info(std::string l,std::string val={}){ Row r; r.label=std::move(l); r.value=std::move(val); r.info=true; v.push_back(std::move(r)); }
	Row& Item(const char* l,const char* help){ Row r; r.label=l; r.help=help; v.push_back(std::move(r)); return v.back(); }
	Row& Toggle(const char* l,bool& b,const char* help=""){ auto& r=Item(l,help); r.value=b?tr("On","Aan"):tr("Off","Uit"); r.step=[this,&b](int){b=!b;changed=true;}; return r; }
	template<class E> Row& Choice(const char* l,E& e,std::vector<const char*> names,const char* help=""){ auto& r=Item(l,help); const int n=int(names.size()); r.value=names[size_t(std::clamp(int(e),0,n-1))]; r.step=[this,&e,n](int d){e=E((int(e)+d+n)%n);changed=true;}; return r; }
	Row& Slider(const char* l,float& f,float lo,float hi,float inc,const char* fmt="%.2f",float shown=1,const char* help=""){ auto& r=Item(l,help); char b[32]; std::snprintf(b,32,fmt,double(f*shown)); r.value=b; r.frac=(f-lo)/(hi-lo);
		auto snap=[=,this,&f](float x){f=std::clamp(lo+std::round((x-lo)/inc)*inc,lo,hi);changed=true;}; r.step=[snap,&f,inc](int d){snap(f+float(d)*inc);}; r.set=[snap,lo,hi](float t){snap(lo+t*(hi-lo));}; return r; }
	Row& Action(const char* l,std::function<void()> f,const char* help=""){ auto& r=Item(l,help); r.press=std::move(f); return r; }
};
}
static const char* ActionName(int a){ switch(a){case PadFire:return tr("Shoot","Schieten");case PadBomb:return tr("Rocket","Raket");case PadStart:return "Start";case PadCoin:return tr("Insert coin","Munt inwerpen");default:return tr("Open this menu","Dit menu openen");} }

static void PictureRows(Rows& m,Config& c,const Renderer& r,UiState& ui){
	auto& g=c.gfx;
	m.Head(tr("Presets","Voorkeuzes"));
	m.Action(tr("Purist 1991","Puristisch 1991"),[&]{g=GraphicsConfig::Make(Preset::Purist1991);m.changed=true;},tr("The original arcade picture, pixel for pixel. Shortcut: F2.","Het originele kastbeeld, pixel voor pixel. Sneltoets: F2."));
	m.Action(tr("Ultra modern","Ultra modern"),[&]{const auto h=g.hdr;g=GraphicsConfig::Make(Preset::UltraModern);g.hdr=h;m.changed=true;},tr("Widescreen, smooth motion and all improvements. Shortcut: F3.","Breedbeeld, vloeiende beweging en alle verbeteringen. Sneltoets: F3."));
	m.Head(tr("Screen","Scherm"));
	m.Choice(tr("Aspect ratio","Beeldverhouding"),g.aspect,{tr("4:3 (original)","4:3 (origineel)"),"16:9","21:9"},tr("Widescreen shows more of the level. Nothing is stretched.","Breedbeeld laat meer van het level zien. Er wordt niets uitgerekt."));
	if(g.aspect!=AspectMode::Arcade4x3){
		m.Toggle(tr("Continue backgrounds","Achtergrond doortrekken"),g.edgeFill,tr("Some backgrounds stop at the old 4:3 edge. This lets their pattern run on.","Sommige achtergronden stoppen bij de oude 4:3-rand. Hun patroon loopt dan gewoon door.")).sub=true;
		m.Toggle(tr("Energy and score at the screen edge","Energie en score aan de schermrand"),g.hudEdges).sub=true;
		m.Toggle(tr("Shoot in the extra edges","Schieten in de randen"),g.edgeAim,tr("Hit what is in the extra picture on both sides. The cabinet could not do that; it makes the game a little easier.","Je kunt ook raken wat in de extra beeldranden staat. Dat kon op de kast niet en maakt het spel iets makkelijker.")).sub=true; }
	auto& fs=m.Toggle(tr("Full screen","Volledig scherm"),c.input.fullscreen,tr("Shortcut: F11 or Alt+Enter.","Sneltoets: F11 of Alt+Enter.")); fs.step=[&ui](int){ui.toggleFullscreen=true;};
	if(r.Cards().size()>1||!c.game.graphicsCard.empty()){ auto& gc=m.Item(tr("Graphics card","Videokaart"),tr("For computers with more than one. Automatic takes the fastest one that works. Works after you start the program again.","Voor computers met meer dan één kaart. Automatisch neemt de snelste die werkt. Werkt nadat je het programma opnieuw start.")); gc.value=c.game.graphicsCard.empty()?tr("Automatic","Automatisch"):c.game.graphicsCard;
		gc.step=[&m,&c,&r](int d){ const auto& v=r.Cards(); const int n=int(v.size())+1; int at=0; for(int i=0;i<n-1;i++)if(v[size_t(i)]==c.game.graphicsCard)at=i+1; at=(at+d+n)%n; c.game.graphicsCard=at?v[size_t(at-1)]:""; m.changed=true; }; }
	m.Toggle(tr("Whole scaling factors only","Alleen hele schaalfactoren"),g.integerScaling);
	m.Toggle(tr("Lit border (bezel)","Verlichte rand (bezel)"),g.bezel,tr("For your own border, put bezel.dds next to the program.","Eigen rand: zet bezel.dds naast het programma."));
	m.Head(tr("Motion","Beweging"));
	m.Toggle(tr("Smooth motion","Vloeiende beweging"),g.interpolation,tr("Draws steps between two game ticks of 54.7 Hz. Costs one tick (18 ms) of extra picture delay; your crosshair always follows at once.","Tekent tussenstappen tussen twee speltikken van 54,7 Hz. Kost een tik (18 ms) extra beeldvertraging; je richtkruis volgt altijd direct."));
	m.Toggle("VSync",g.vsync,r.TearingAvailable()?"":tr("Tearing / VRR is not available on this system.","Tearing / VRR is op dit systeem niet beschikbaar."));
	static constexpr int fps[]={0,60,90,120,144,165,240,360}; auto& lim=m.Item(tr("Frame rate limit","Maximale beeldsnelheid"),""); lim.value=g.fpsLimit?std::to_string(g.fpsLimit)+" fps":tr("None","Geen");
	lim.step=[&m,&g](int d){const int n=int(std::size(fps));int i=0;while(i<n-1&&fps[i]<g.fpsLimit)i++;g.fpsLimit=fps[(i+d+n)%n];m.changed=true;};
	m.Head(tr("Sharpness and colour","Scherpte en kleur"));
	m.Choice(tr("Sprite scaling","Schaling van sprites"),g.filter,{tr("Blocks (original)","Blokjes (origineel)"),tr("Sharp","Scherp"),tr("Smooth","Vloeiend")});
	m.Slider(tr("Render scale","Renderschaal"),g.renderScale,0.5f,2,0.05f,"%.0f%%",100,tr("Internal resolution compared with the window.","Interne resolutie ten opzichte van het venster."));
	m.Toggle(tr("Smooth colour gradients","Vloeiende kleurverlopen"),g.deband); if(g.deband)m.Slider(tr("Strength","Sterkte"),g.debandStrength,0,1,0.05f,"%.0f%%",100).sub=true;
	m.Toggle(tr("Glow","Gloed"),g.bloom); if(g.bloom)m.Slider(tr("Strength","Sterkte"),g.bloomStrength,0,1.5f,0.05f,"%.0f%%",100).sub=true;
	m.Toggle(tr("Colour correction","Kleurcorrectie"),g.grading); if(g.grading){ m.Slider(tr("Saturation","Verzadiging"),g.saturation,0,2,0.02f).sub=true; m.Slider("Contrast",g.contrast,0.5f,2,0.02f).sub=true; m.Slider("Gamma",g.gamma,0.5f,2,0.02f).sub=true; }
	m.Head(tr("Aiming and comfort","Richten en comfort"));
	m.Choice(tr("Crosshair","Richtkruis"),g.crosshair,{tr("Original (sprite)","Origineel (sprite)"),tr("Cross","Kruis"),tr("Dot","Punt"),tr("Circle","Cirkel"),tr("Hidden","Verborgen")});
	if(g.crosshair!=Crosshair::GameSprite&&g.crosshair!=Crosshair::Hidden)m.Slider(tr("Size","Grootte"),g.crosshairSize,0.3f,3,0.1f,"%.1f").sub=true;
	m.Choice(tr("Screen flashes","Schermflitsen"),g.flash,{tr("Original","Origineel"),tr("Reduced","Gedempt"),tr("Muzzle flash only (OLED)","Alleen mondingsvlam (OLED)")});
	m.Head("HDR");
	m.Choice(tr("Output","Uitvoer"),g.hdr,{tr("Off (SDR)","Uit (SDR)"),"scRGB (16-bit)","HDR10 (10-bit)"},r.HdrAvailable()?"":tr("Turn on HDR for this screen in Windows first.","Zet eerst HDR aan in Windows voor dit scherm."));
	if(g.hdr!=HdrMode::Off){ m.Slider(tr("Brighten plasma and explosions","Oplichten van plasma en explosies"),g.hdrBoost,0,1,0.05f,"%.0f%%",100).sub=true; m.Slider(tr("Paper white","Papierwit"),g.paperWhite,80,500,10,"%.0f nits").sub=true; m.Slider(tr("Peak","Piek"),g.peakNits,200,2000,50,"%.0f nits").sub=true; }
	m.Head(tr("Old monitor","Oude monitor"));
	m.Toggle(tr("CRT look","CRT-beeld"),g.crt); if(g.crt){ m.Slider("Scanlines",g.scanlines,0,1,0.05f,"%.0f%%",100).sub=true; m.Slider(tr("Mask","Masker"),g.mask,0,1,0.05f,"%.0f%%",100).sub=true; m.Slider(tr("Curvature","Bolling"),g.curvature,0,0.5f,0.02f).sub=true; }
	m.Slider(tr("Cabinet mirror","Kastspiegel"),g.mirrorGlass,0,1,0.05f,"%.0f%%",100);
	m.Head(tr("HD sprites","HD-sprites"));
	m.Toggle(tr("Use replacements","Vervangingen gebruiken"),g.hdSprites,tr("Uses the pictures in the hd folder.","Gebruikt de plaatjes in de map hd.")).value+=" ("+std::to_string(r.HdCount())+")";
	m.Action(tr("Export the sprites on screen","Exporteer sprites in beeld"),[&]{ui.exportSprites=true;},tr("Writes templates to the hd_export folder.","Schrijft sjablonen naar de map hd_export."));
	m.Action(tr("Reload shaders","Shaders herladen"),[&]{ui.reloadShaders=true;},tr("Shortcut: F5.","Sneltoets: F5."));
}

void DrawMenu(Config& c,EngineLoop& e,const Renderer& r,const Pads& pads,Guns& guns,const Outputs& tcp,const Music& music,UiState& ui,const MenuInput& in){
	if(!ui.menu||ui.scanner||guns.SetupPlayer()>=0)return;
	CheatState cheats; e.WithMachine([&](YUnit&,auto&){cheats=e.cheats;}); int jump=0; bool reset=false,input=false,game=false; const int lastTab=ui.tab;
	ui.tab=(ui.tab+in.nextTab-in.prevTab+TabCount*8)%TabCount; const int shown=ui.tab;   // a click on another page takes effect next frame
	Rows m,mc,mi,mg;                                         // one 'changed' flag per kind of setting
	const char* tabs[TabCount]={"Cheats",tr("Picture","Beeld"),tr("Game","Spel"),tr("Controls","Besturing"),tr("Sound","Geluid")}; Rows* rows=&m;
	switch(ui.tab){
	case TabCheats: { rows=&mc;
		auto who=[&](const char* l,bool PlayerCheats::*f){ auto& p=cheats.player; const int v=int(p[0].*f)|int(p[1].*f)<<1; auto& row=mc.Item(l,""); row.value=v==0?tr("Off","Uit"):v==1?tr("Player 1","Speler 1"):v==2?tr("Player 2","Speler 2"):tr("Both players","Beide spelers"); row.step=[&mc,&p,f,v](int d){const int n=(v+d+4)&3;p[0].*f=n&1;p[1].*f=n&2;mc.changed=true;}; };
		mc.Head(tr("Players","Spelers")); who(tr("Unlimited energy","Onbeperkte energie"),&PlayerCheats::energy); who(tr("Unlimited gun power","Onbeperkte munitie (gunpower)"),&PlayerCheats::gunPower); who(tr("Unlimited rockets","Onbeperkte raketten"),&PlayerCheats::rockets);
		mc.Toggle(tr("Unlimited continues (99 credits)","Onbeperkte continues (99 credits)"),cheats.credits99,tr("Not needed with Free Play.","Niet nodig met Free Play."));
		mc.Toggle(tr("Indestructible truck and SWAT van","Onverwoestbare truck en SWAT-busje"),cheats.protectVehicle,tr("Level 3 and level 6. In level 6 the helicopter stays above the van until you shoot it down.","Level 3 en level 6. In level 6 blijft de helikopter boven het busje hangen tot je hem neerschiet."));
		mc.Head(tr("Level select","Level kiezen")); const auto& st=map::Stages[size_t(std::clamp(ui.pickStage,1,7)-1)];
		auto& lv=mc.Item("Level",""); lv.value=tr(st.name,st.nameNl); lv.step=[&](int d){ui.pickStage=(ui.pickStage-1+d+7)%7+1; if(cheats.startStage!=1)cheats.startStage=ui.pickStage; mc.changed=true;};
		mc.Action(tr("Start this level now","Dit level nu starten"),[&]{jump=ui.pickStage;},tr("Restarts the cabinet and begins in this level.","Herstart de kast en begint direct in dit level."));
		auto& also=mc.Item(tr("Normal start also begins here","Gewone start begint ook hier"),""); also.value=cheats.startStage!=1?tr("On","Aan"):tr("Off","Uit"); also.step=[&](int){cheats.startStage=cheats.startStage!=1?1:ui.pickStage;mc.changed=true;};
		mc.Head(tr("Advanced","Gevorderd")); mc.Action(tr("RAM scanner","RAM-scanner"),[&]{ui.scanner=true;},tr("Find and freeze values in the game's memory. Works best with a mouse.","Zoek waarden in het spelgeheugen en zet ze vast. Gaat het handigst met een muis.")); break; }
	case TabPicture: PictureRows(m,c,r,ui); break;
	case TabGame: rows=&mg;
		mg.Head(tr("Cabinet","Kast"));
		mg.Toggle("Free Play",c.game.freePlay,tr("On: just press Start. Off: insert coins first. If the game does not follow at once, choose Restart game.","Aan: alleen op Start drukken. Uit: eerst munten inwerpen. Neemt het spel dit niet meteen over, kies dan Spel herstarten."));
		mg.Action(tr("Restart game","Spel herstarten"),[&]{reset=true;},tr("Turns the cabinet off and on again. Scores are kept.","Zet de kast uit en weer aan. Scores blijven bewaard."));
		mg.Action(tr("Cabinet test menu","Testmenu van de kast"),[&]{ui.service=true;ui.menu=false;},tr("Difficulty, energy, bombs and more, as on the real cabinet. Ends a running game. Shortcut: F10.","Moeilijkheid, energie, raketten en meer, zoals op de echte kast. Een lopend spel stopt dan. Sneltoets: F10."));
		mg.Head(tr("Program","Programma"));
		{ auto& l=mg.Item(tr("Language","Taal"),""); l.value=c.game.dutch?"Nederlands":"English"; l.step=[&](int){c.game.dutch=!c.game.dutch;mg.changed=true;}; }
		mg.Toggle(tr("Pause while this menu is open","Pauze zolang dit menu open is"),c.game.pauseInMenu);
		mg.Toggle(tr("Show measurements","Meetwaarden tonen"),ui.overlay,tr("Shortcut: F9.","Sneltoets: F9."));
		mg.Action(tr("Resume","Verder spelen"),[&]{ui.menu=false;}); mg.Action(tr("Quit","Afsluiten"),[&]{ui.quit=true;}); break;
	case TabControls: { rows=&mi; auto& i=c.input;
		mi.Head("Controllers");
		for(int p=0;p<2;p++){ const auto* d=pads.ForPlayer(p,i.padPlayer); mi.Info(p?tr("Player 2","Speler 2"):tr("Player 1","Speler 1"),d?Pads::Name(d)+(p?"":tr(" + mouse"," + muis")):p?tr("no controller","geen controller"):tr("mouse","muis")); }
		mi.Choice(tr("First controller plays","Eerste controller speelt"),i.padPlayer,{tr("Player 1","Speler 1"),tr("Player 2","Speler 2")},tr("The controller that is used first counts as the first. Choose Player 2 to play together with one mouse and one controller.","De controller die het eerst gebruikt wordt, telt als eerste. Kies Speler 2 om samen te spelen met een muis en een controller."));
		{ auto& s=mi.Item(tr("Aiming speed","Richtsnelheid"),""); s.value=std::to_string(i.padSpeed); s.frac=float(i.padSpeed-1)/9; s.step=[&](int d){i.padSpeed=std::clamp(i.padSpeed+d,1,10);mi.changed=true;}; s.set=[&](float t){i.padSpeed=1+int(std::lround(t*9));mi.changed=true;}; }
		mi.Slider(tr("Dead zone","Dode zone"),i.deadZone,0,0.5f,0.01f,"%.0f%%",100,tr("Raise this when the crosshair drifts by itself.","Zet dit hoger als het richtkruis uit zichzelf beweegt."));
		mi.Toggle(tr("Rumble when shooting","Trillen bij het schieten"),i.rumble);
		mi.Head(tr("Buttons","Knoppen"));
		for(int a=0;a<PadActions;a++){ auto& b=mi.Item(ActionName(a),tr("Select this and press the new button on the controller. Esc cancels.","Kies dit en druk op de nieuwe knop van de controller. Esc annuleert.")); b.value=ui.bindAction==a?tr("Press a button...","Druk op een knop..."):pads.ButtonNames(i.binds[size_t(a)]); b.press=[&ui,a]{ui.bindAction=a;}; }
		mi.Action(tr("Restore default buttons","Standaardknoppen terugzetten"),[&]{i.binds=DefaultBinds;mi.changed=true;});
		mi.Head(tr("Mouse and light gun","Muis en lightgun"));
		mi.Toggle(tr("Two mice / light guns","Twee muizen / lightguns"),i.twoMice,tr("Player 1 and 2 each get their own mouse or light gun. The game then holds on to the cursor.","Speler 1 en 2 krijgen elk hun eigen muis of lightgun. De cursor wordt dan door het spel vastgehouden."));
		mi.Head(tr("Arcade guns and analog joysticks","Arcade guns en analoge joysticks"));
		for(int p=0;p<2;p++){ auto& g=i.guns[size_t(p)]; auto& row=mi.Action(p?tr("Player 2: set up","Speler 2: instellen"):tr("Player 1: set up","Speler 1: instellen"),[&guns,p]{guns.StartSetup(p);},tr("For a gun or joystick that Windows shows as a game controller, and for a Wii remote. Shoot at three targets and press the buttons you want to use.","Voor een gun of joystick die Windows als spelcontroller ziet, en voor een Wii-afstandsbediening. Schiet op drie doelen en druk op de knoppen die je wilt gebruiken."));
			row.value=g.Set()?(g.name.empty()?"joystick":g.name)+(guns.For(p).on?"":tr(" (not connected)"," (niet aangesloten)")):guns.For(p).on?guns.For(p).name:tr("not used","niet gebruikt");
			if(g.Set())mi.Action(tr("Do not use it any more","Niet meer gebruiken"),[&mi,&g]{g={};mi.changed=true;}).sub=true; }
		mi.Toggle(tr("Wii remotes","Wii-afstandsbedieningen"),i.wii,tr("Pair the remote with Windows first, or use a DolphinBar in mode 4. Needs a sensor bar. B shoots, A is rocket, + is start. Experimental.","Koppel hem eerst aan Windows, of gebruik een DolphinBar in stand 4. Vraagt een sensorbalk. B schiet, A is raket, + is start. Experimenteel.")).value+=i.wii?" ("+std::to_string(guns.WiiCount())+")":"";
		mi.Toggle(tr("Recoil signals (TCP port 8000)","Recoil-signalen (TCP-poort 8000)"),i.outputs,tr("For MAMEHooker or Hook of the Reaper on this computer: P1_CtmRecoil and P2_CtmRecoil follow the recoil of the cabinet's guns.","Voor MAMEHooker of Hook of the Reaper op deze computer: P1_CtmRecoil en P2_CtmRecoil volgen de terugslag van de guns op de kast.")).value+=tcp.State()==Outputs::Connected?tr(", connected",", verbonden"):tcp.State()==Outputs::PortBusy?tr(", port in use",", poort bezet"):"";
		mi.Head(tr("Keyboard and mouse","Toetsenbord en muis"));
		mi.Info(tr("Aim, shoot, rocket","Richten, schieten, raket"),tr("mouse, left button, right button","muis, linkerknop, rechterknop")); mi.Info("Start",tr("1 (player 2: 2)","1 (speler 2: 2)")); mi.Info(tr("Insert coin","Munt inwerpen"),tr("5 (player 2: 6)","5 (speler 2: 6)")); mi.Info(tr("Pause","Pauze"),"P"); mi.Info(tr("Cabinet test menu","Testmenu van de kast"),"F10"); break; }
	default: { m.Head(tr("Sound","Geluid")); m.Slider("Volume",c.input.volume,0,1,0.05f,"%.0f%%",100); m.Toggle(tr("Mute","Stil"),c.input.mute);
		auto& mu=c.music; m.Head(tr("Music","Muziek"));
		m.Choice(tr("Soundtrack","Soundtrack"),mu.source,{tr("Arcade (original)","Arcade (origineel)"),tr("Genesis, your own files","Genesis, eigen bestanden"),tr("T2 film, your own files","T2-film, eigen bestanden")},tr("Plays your own mp3, flac or wav files instead of the cabinet's music. Effects and speech stay. No music is included.","Speelt je eigen mp3-, flac- of wav-bestanden in plaats van de muziek van de kast. Effecten en stemmen blijven. Er zit geen muziek bij."));
		if(mu.source==MusicSource::Arcade)break; auto& set=mu.Current(); const auto& list=music.Folder();
		m.Slider(tr("Music volume","Volume van de muziek"),mu.volume,0,1,0.05f,"%.0f%%",100).sub=true;
		{ auto& f=m.Action(tr("Folder","Map"),[&]{ui.pickFile=MusicSlots;},tr("Files with \"level 1\", \"title\" or \"ending\" in their name find their own place. The other ones fill the levels in order.","Bestanden met \"level 1\", \"title\" of \"ending\" in de naam vinden zelf hun plek. De andere vullen de levels op volgorde.")); f.sub=true; f.value=ToUtf8(music.FolderPath(mu).filename())+" ("+std::to_string(list.size())+")"; }
		m.Action(tr("Everything automatic","Alles automatisch"),[&]{set.files={};m.changed=true;}).sub=true;
		for(int s=0;s<MusicSlots;s++){ static constexpr const char* en[]={"Title screen","","","","","","","","Level completed","Continue and high scores","Ending"}; static constexpr const char* nl[]={"Titelscherm","","","","","","","","Level gehaald","Doorgaan en topscores","Einde"};
			const bool level=s>=MusicLevel1&&s<=MusicLevel7; const auto& st=map::Stages[size_t(level?s-MusicLevel1:0)]; const std::string label=level?"Level "+std::string(tr(st.name,st.nameNl)):tr(en[s],nl[s]); auto& want=set.files[size_t(s)]; const auto& file=music.File(s);
			auto& row=m.Item(label.c_str(),tr("Select this to choose a file. Left and right go through the files in the folder, automatic and arcade music.","Kies dit om een bestand te kiezen. Links en rechts lopen door de bestanden in de map, automatisch en arcademuziek.")); row.press=[&ui,s]{ui.pickFile=s;};
			std::string v=file.empty()?tr("Arcade music","Arcademuziek"):ToUtf8(file.stem()); if(v.size()>34){size_t n=31;while(n&&(v[n]&0xc0)==0x80)n--;v=v.substr(0,n)+"...";} row.value=v+(want.empty()?" (auto)":"");
			row.step=[&m,&want,&list](int d){ const int n=int(list.size())+2; int at=want.empty()?0:want=="-"?1:0; for(size_t k=0;k<list.size();k++)if(ToUtf8(list[k])==want)at=int(k)+2; at=(at+d+n)%n; want=at==0?"":at==1?"-":ToUtf8(list[size_t(at-2)]); m.changed=true; }; }
		break; }
	}

	// ---- layout: everything scales with the window, so it reads the same on a laptop and on a television
	auto& io=ImGui::GetIO(); const float W=io.DisplaySize.x,H=io.DisplaySize.y,k=std::max(0.5f,std::min(W/1000,H/720)),px=20*k,rowH=32*k;
	const float pw=std::min(W,940*k),ph=std::min(H,680*k),x0=std::floor((W-pw)/2),y0=std::floor((H-ph)/2),x1=x0+pw,y1=y0+ph,pad=34*k; const float top=y0+126*k,bottom=y1-78*k,view=bottom-top;
	ImGui::SetNextWindowPos({0,0}); ImGui::SetNextWindowSize(io.DisplaySize);
	ImGui::Begin("##menu",nullptr,ImGuiWindowFlags_NoDecoration|ImGuiWindowFlags_NoBackground|ImGuiWindowFlags_NoNav|ImGuiWindowFlags_NoMove|ImGuiWindowFlags_NoSavedSettings|ImGuiWindowFlags_NoBringToFrontOnFocus);
	auto* d=ImGui::GetWindowDrawList(); const ImVec2 mouse=io.MousePos; const bool moved=io.MouseDelta.x!=0||io.MouseDelta.y!=0,left=ImGui::IsMouseClicked(0),right=ImGui::IsMouseClicked(1);
	const ImU32 white=IM_COL32(255,255,255,255),text=IM_COL32(206,210,220,255),dim=IM_COL32(140,146,160,255),gold=IM_COL32(255,200,92,255),red=IM_COL32(150,32,28,255),bright=IM_COL32(200,40,32,255);
	auto width=[&](ImFont* f,float s,const std::string& t){return f->CalcTextSizeA(s,FLT_MAX,0,t.c_str()).x;};
	auto put=[&](ImFont* f,float s,float x,float y,ImU32 col,const std::string& t){d->AddText(f,s,{std::floor(x),std::floor(y)},col,t.c_str());};
	auto arrow=[&](float x,float y,float dir,ImU32 col){const float a=5*k;const ImVec2 p[3]={{x-dir*a*0.5f,y-a},{x+dir*a*0.5f,y},{x-dir*a*0.5f,y+a}};d->AddPolyline(p,3,col,0,2*k);};
	d->AddRectFilled({0,0},{W,H},IM_COL32(0,0,0,130)); d->AddRectFilled({x0,y0},{x1,y1},IM_COL32(16,18,26,244)); d->AddRectFilled({x0,y0},{x1,y0+4*k},bright);
	put(bold,32*k,x0+pad,y0+18*k,white,tr("Settings","Instellingen"));
	{ float x=x0+pad-14*k; const float y=y0+74*k,h=36*k; for(int t=0;t<TabCount;t++){ const float w=width(bold,px,tabs[t])+28*k; const bool over=mouse.x>=x&&mouse.x<x+w&&mouse.y>=y&&mouse.y<y+h; if(t==ui.tab){d->AddRectFilled({x,y},{x+w,y+h},red);}else if(over)d->AddRectFilled({x,y},{x+w,y+h},IM_COL32(60,34,38,255));
		put(bold,px,x+14*k,y+7*k,t==ui.tab?white:dim,tabs[t]); if(over&&left&&ui.bindAction<0)ui.tab=t; x+=w+4*k; }
	  d->AddRectFilled({x0+pad-14*k,y+h},{x1-pad+14*k,y+h+2*k},red); }

	auto& v=rows->v; int& sel=ui.sel[size_t(shown)]; const int n=int(v.size()); auto ok=[&](int i){return !v[size_t(i)].head&&!v[size_t(i)].info;};
	if(lastTab!=ui.tab){ui.scroll=0;ui.reveal=true;}
	const bool tabClicked=ui.tab!=shown;
	if(!tabClicked&&n){
		sel=std::clamp(sel,0,n-1); auto move=[&](int dir){int i=sel;do i=(i+dir+n)%n;while(!ok(i)&&i!=sel);sel=i;ui.reveal=true;}; if(!ok(sel))move(1);
		const bool listening=ui.bindAction>=0;
		if(!listening){for(int i=0;i<in.down;i++)move(1);for(int i=0;i<in.up;i++)move(-1);}
		if(ui.reveal){ const bool first=std::none_of(v.begin(),v.begin()+sel,[](const Row& q){return !q.head&&!q.info;}); const float a=first?0:float(sel)*rowH; ui.scroll=std::clamp(ui.scroll,std::min(a,float(sel+1)*rowH+(sel+1<n?rowH*0.5f:0)-view),a); ui.reveal=false; }
		if(io.MouseWheel!=0)ui.scroll-=io.MouseWheel*rowH*2;
		// The tail of a list can be plain information; let "down" on the last item show it.
		if(in.down&&std::none_of(v.begin()+sel+1,v.end(),[](const Row& q){return !q.head&&!q.info;}))ui.scroll=FLT_MAX;
		ui.scroll=std::clamp(ui.scroll,0.f,std::max(0.f,float(n)*rowH-view));
		static int drag=-1; if(!ImGui::IsMouseDown(0)||listening)drag=-1; int hot=-1;
		const float barW=170*k,vx=x1-pad; auto bar=[&]{return std::clamp((mouse.x-(vx-barW))/barW,0.f,1.f);};
		if(mouse.x>=x0&&mouse.x<x1&&mouse.y>=top&&mouse.y<bottom){const int i=int((mouse.y-top+ui.scroll)/rowH);if(i>=0&&i<n&&ok(i))hot=i;}
		if(hot>=0&&!listening&&drag<0&&(moved||left||right))sel=hot;
		std::function<void()> todo;                          // run after drawing: it may change what the rows point at
		if(!listening){ auto& s=v[size_t(sel)]; const int dir=in.right-in.left;
			if(dir&&s.step)todo=[&s,dir]{s.step(dir>0?1:-1);}; else if(in.ok)todo=[&s]{if(s.press)s.press();else if(s.step)s.step(1);};
			if(hot>=0&&(left||right)){ if(s.set&&left&&mouse.x>=vx-barW-8*k)drag=sel; else if(s.press){if(left)todo=s.press;} else if(s.step){const int q=right?-1:1;todo=[&s,q]{s.step(q);};} } if(drag==sel&&s.set&&(moved||left)){const float t=bar();todo=[&s,t]{s.set(t);};} }
		d->PushClipRect({x0,top},{x1,bottom});
		for(int i=0;i<n;i++){ const Row& q=v[size_t(i)]; const float y=top+float(i)*rowH-ui.scroll; if(y>bottom||y+rowH<top)continue; const float ty=y+(rowH-px)/2-1*k; const bool on=i==sel;
			if(q.head){put(bold,16*k,x0+pad,y+11*k,bright,q.label);continue;}
			if(on)d->AddRectFilled({x0+pad-14*k,y},{x1-pad+14*k,y+rowH},red);
			ImFont* f=on?bold:regular; put(f,px,x0+pad+(q.sub?26*k:0),ty,q.info?dim:on?white:text,q.label);
			if(q.frac>=0){ const float b=vx-barW,yc=y+rowH/2,xf=b+barW*std::clamp(q.frac,0.f,1.f); d->AddRectFilled({b,yc-3*k},{vx,yc+3*k},IM_COL32(70,74,88,255),3*k); d->AddRectFilled({b,yc-3*k},{xf,yc+3*k},on?white:gold,3*k); d->AddCircleFilled({xf,yc},7*k,on?white:gold); put(f,px,b-18*k-width(f,px,q.value),ty,on?white:gold,q.value); }
			else if(!q.value.empty()){ const bool ar=on&&q.step; const float xe=vx-(ar?16*k:0),w=width(f,px,q.value); put(f,px,xe-w,ty,q.info?dim:on?white:gold,q.value); if(ar){arrow(vx-3*k,y+rowH/2,1,white);arrow(xe-w-13*k,y+rowH/2,-1,white);} }
			else if(q.press&&on)arrow(vx-3*k,y+rowH/2,1,white); }
		d->PopClipRect();
		if(float(n)*rowH>view+1){ const float h=view*view/(float(n)*rowH),y=top+ui.scroll/(float(n)*rowH)*view; d->AddRectFilled({x1-9*k,y},{x1-5*k,y+h},IM_COL32(110,114,128,255),2*k); }
		const std::string help=v[size_t(sel)].help; d->AddRectFilled({x0+pad-14*k,bottom+4*k},{x1-pad+14*k,bottom+5*k},IM_COL32(60,64,78,255));
		if(!help.empty())d->AddText(regular,17*k,{std::floor(x0+pad),std::floor(bottom+10*k)},text,help.c_str(),nullptr,pw-2*pad);
		if(todo)todo();
	}
	if(v.empty()||tabClicked||v[size_t(std::clamp(sel,0,n-1))].help.empty()){ const auto A=pads.ButtonNames(PadBit(SDL_GAMEPAD_BUTTON_SOUTH)),B=pads.ButtonNames(PadBit(SDL_GAMEPAD_BUTTON_EAST)),L=pads.ButtonNames(PadBit(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER)),R=pads.ButtonNames(PadBit(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER));
		put(regular,17*k,x0+pad,bottom+10*k,dim,std::string("Controller: ")+L+" / "+R+tr(" other page, left/right changes, "," andere pagina, links/rechts wijzigt, ")+A+tr(" selects, "," kiest, ")+B+tr(" closes."," sluit."));
		put(regular,17*k,x0+pad,bottom+32*k,dim,tr("Keyboard: Tab, arrows, Enter, Esc.  Mouse: click to change, right button goes back.","Toetsenbord: Tab, pijltjes, Enter, Esc.  Muis: klik om te wijzigen, rechterknop gaat terug.")); }
	ImGui::End();

	if(mc.changed)e.WithMachine([&](YUnit&,auto&){e.cheats=cheats;}); input=mi.changed; game=mg.changed;
	if(m.changed||input||game){c.gfx.Sanitize();c.input.Sanitize();ui.dirty=true;} if(in.close&&ui.bindAction<0)ui.menu=false;
	if(jump){ui.service=false;e.JumpToStage(jump);ui.menu=false;} if(reset){ui.service=false;e.ResetGame();ui.menu=false;}
}
void DrawScanner(EngineLoop& e,UiState& ui){
	if(!ui.scanner)return; const float em=ImGui::GetFontSize(); ImGui::SetNextWindowSize({em*36,0},ImGuiCond_FirstUseEver); ImGui::SetNextWindowPos({em*2,em*2},ImGuiCond_FirstUseEver);
	if(ImGui::Begin(tr("RAM scanner###scan","RAM-scanner###scan"),&ui.scanner,ImGuiWindowFlags_AlwaysAutoResize))ScannerTab(e); ImGui::End();
}
void DrawGunSetup(const Guns& g){
	if(g.SetupPlayer()<0)return; auto* d=ImGui::GetForegroundDrawList(); const auto s=ImGui::GetIO().DisplaySize; const float k=std::max(0.5f,std::min(s.x/1000,s.y/720)); const int st=g.SetupStep();
	d->AddRectFilled({0,0},s,IM_COL32(8,9,14,245)); const ImU32 white=IM_COL32(255,255,255,255),dim=IM_COL32(150,156,170,255),red=IM_COL32(230,50,40,255);
	auto line=[&](ImFont* f,float size,float y,ImU32 c,const std::string& t){ const float w=f->CalcTextSizeA(size*k,FLT_MAX,0,t.c_str()).x; d->AddText(f,size*k,{std::floor((s.x-w)/2),std::floor(s.y/2+y*k)},c,t.c_str()); };
	line(bold,34,-120,white,g.SetupPlayer()?tr("Set up the gun of player 2","Gun van speler 2 instellen"):tr("Set up the gun of player 1","Gun van speler 1 instellen"));
	if(st<=Guns::BottomRight){ const ImVec2 c{s.x*(st==Guns::TopLeft?Guns::Lo:Guns::Hi),s.y*(st==Guns::BottomRight?Guns::Hi:Guns::Lo)}; const float r=26*k; d->AddCircle(c,r,red,0,4*k);d->AddCircleFilled(c,5*k,white);d->AddLine({c.x-r*1.6f,c.y},{c.x+r*1.6f,c.y},red,2*k);d->AddLine({c.x,c.y-r*1.6f},{c.x,c.y+r*1.6f},red,2*k);
		line(regular,24,-50,white,tr("Aim at the target and pull the trigger.","Richt op het doel en haal de trekker over.")); line(regular,20,-10,dim,std::string(tr("Target ","Doel "))+std::to_string(st+1)+tr(" of 3"," van 3")); if(g.SetupProblem())line(regular,20,40,red,tr("No movement seen. Aim at the new target and try again.","Geen beweging gezien. Richt op het nieuwe doel en probeer opnieuw.")); }
	else { line(regular,24,-50,white,st==Guns::AskBomb?tr("Press the button for rockets.","Druk op de knop voor raketten."):st==Guns::AskStart?tr("Press the button for Start.","Druk op de knop voor Start."):tr("Press the button for inserting a coin.","Druk op de knop voor een munt.")); line(regular,20,-10,dim,tr("Pull the trigger or press Enter to skip this one.","Haal de trekker over of druk op Enter om dit over te slaan.")); }
	line(regular,20,90,dim,tr("Esc: stop","Esc: stoppen"));
}
void DrawStatus(EngineLoop& e,const Renderer& r,UiState& ui,double now){
	const auto fl=ImGuiWindowFlags_NoDecoration|ImGuiWindowFlags_NoInputs|ImGuiWindowFlags_AlwaysAutoResize|ImGuiWindowFlags_NoFocusOnAppearing|ImGuiWindowFlags_NoSavedSettings; const auto ds=ImGui::GetIO().DisplaySize;
	if(ui.overlay){ImGui::SetNextWindowPos({ds.x-10,10},ImGuiCond_Always,{1,0});ImGui::SetNextWindowBgAlpha(0.6f);if(ImGui::Begin("##o",nullptr,fl))ImGui::Text(tr("%.0f fps   game %.2f ms/tick   tick %" PRIu64 "\n%s\n%s","%.0f fps   spel %.2f ms/tik   tik %" PRIu64 "\n%s\n%s"),ui.fps,e.simMs.load(),e.ticks.load(),r.AdapterName().c_str(),recomp_available?tr("statically recompiled","statisch gerecompileerd"):"interpreter");ImGui::End();}
	if(ui.service&&!ui.AnyOpen()){ ImGui::SetNextWindowPos({ds.x*0.5f,2},ImGuiCond_Always,{0.5f,0.f});ImGui::SetNextWindowBgAlpha(0.8f); if(ImGui::Begin("##t",nullptr,fl))ImGui::TextUnformatted(tr("Arrow keys, d-pad or mouse wheel: up and down     Enter, A or shoot: choose     Esc or B: back to the game","Pijltjes, d-pad of muiswiel: omhoog en omlaag     Enter, A of schieten: kiezen     Esc of B: terug naar het spel"));ImGui::End(); }
	else if(now<ui.statusUntil){const bool top=ui.AnyOpen();ImGui::SetNextWindowPos({ds.x*0.5f,top?ds.y*0.04f:ds.y-20},ImGuiCond_Always,{0.5f,top?0.f:1.f});if(ImGui::Begin("##s",nullptr,fl))ImGui::TextUnformatted(ui.status.c_str());ImGui::End();}
}
}
