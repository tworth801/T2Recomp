// engine_test <rom.zip>: end-to-end checks against the real program.
#include "EngineLoop.hpp"
#include "HdSprites.hpp"
#include <cstdio>
#include <cstring>
using namespace t2; static int fails=0;
#define CHECK(c) do{ const bool ok_=(c); std::printf("%s  %s\n",ok_?"ok  ":"FAIL",#c); fails+=!ok_; }while(0)
int main(int c,char**v){
	if(c<2){std::puts("usage: engine_test <rom.zip>");return 2;}
	{ // bridge
		std::vector<uint8_t> r(0x20000); std::vector<uint16_t> cm(0x4000); YUnitMemoryBridge b(r,cm);
		CHECK(b.Write<uint32_t>(0x01000010,0x11223344u).has_value()); CHECK(b.Read<uint16_t>(0x01000010)==0x3344); CHECK(b.Read<uint16_t>(0x01000020)==0x1122); CHECK(b.Read<uint8_t>(0x01000018)==0x33);
		CHECK(b.Read<uint16_t>(0x01000011).error()==MemError::Misaligned); CHECK(b.Read<uint32_t>(0x010FFFF0).error()==MemError::OutOfRange); CHECK(b.Read<uint8_t>(0x00FFFFF8).error()==MemError::OutOfRange);
		CHECK(b.Deref(map::VehiclePtr,map::ObjectPool,map::ObjectPoolEnd).error()==MemError::NullPointer);
	}
	{ // controller buttons: an action never ends up without a button
		InputConfig i; i.Bind(PadFire,1u<<3); CHECK(i.binds[PadFire]==1u<<3); CHECK(i.binds[PadMenu]==DefaultBinds[PadFire]); i.Bind(PadBomb,1u<<6); CHECK(i.binds[PadStart]==DefaultBinds[PadBomb]); for(auto b:i.binds)CHECK(b!=0);
		i.binds[0]=0; i.padSpeed=99; i.Sanitize(); CHECK(i.binds==DefaultBinds&&i.padSpeed==10); CHECK(GameConfig{}.freePlay&&!GameConfig{}.dutch&&InputConfig{}.padPlayer==0);
	}
	{ // the player's own music: which file goes with which moment
		auto m=MatchTracks({"01 Title.mp3","02 Stage 1.mp3","03 Stage 2.mp3","10 Level 10.mp3","Steel Mill.mp3","Game Over.flac","Ending.wav"}); CHECK(m[MusicTitle]==0&&m[MusicLevel1]==1&&m[MusicLevel1+1]==2&&m[MusicLevel7]==4&&m[MusicContinue]==5&&m[MusicEnding]==6&&m[MusicLevel1+2]==3&&m[MusicLevel1+3]==-1);
		auto n=MatchTracks({"a.mp3","b.mp3"}); CHECK(n[MusicLevel1]==0&&n[MusicLevel1+1]==1&&n[MusicTitle]==-1);
		MusicDirector d; d.Frame(1,false); CHECK(d.slot==MusicTitle); d.Frame(1,true); CHECK(d.slot==MusicLevel1); d.Command(0x0c); d.Frame(1,true); CHECK(d.slot==MusicComplete); d.Frame(2,true); CHECK(d.slot==MusicLevel1+1); d.Frame(23,true); CHECK(d.slot==MusicLevel1+2); d.Frame(3,false); CHECK(d.slot==MusicContinue); d.Command(1); CHECK(d.slot==MusicTitle); d.Frame(8,true); CHECK(d.slot==MusicEnding); }
	std::string err; auto roms=load_romset(v[1],err); if(!err.empty()){std::puts(err.c_str());return 2;}
	const auto nv=std::filesystem::temp_directory_path()/"t2_test_nvram.bin"; std::filesystem::remove(nv);
	EngineLoop e(std::make_unique<YUnit>(roms),nv); PadInput p; e.RunFrames(300,p);
	auto rd=[&](map::BitAddr a){int r=0;e.WithMachine([&](YUnit&,YUnitMemoryBridge&b){r=b.Read<uint16_t>(a).value_or(0);});return r;};
	auto idle=[&](int stage,bool cheat,int maxFrames){ e.WithMachine([&](YUnit&,auto&){e.cheats={};e.cheats.player[0].energy=true;e.cheats.protectVehicle=cheat;}); e.JumpToStage(stage); for(int f=0;f<maxFrames;f+=4){e.RunFrames(4,p);if(rd(map::Stage)!=stage)break;} return rd(map::Stage); };
	// free play: without credits, Start begins a game; with it off, Start does nothing
	{ auto begin=[&](bool on){ e.SetFreePlay(on); e.WithMachine([&](YUnit&h,auto&){h.cmos[map::CmosCredits]=0;h.cmos[map::CmosCreditsCheck]=0xff;}); e.ResetGame(); e.RunFrames(420,p); p.start[0]=true; e.RunFrames(6,p); p.start[0]=false; e.RunFrames(250,p); return rd(map::Player[0]+map::player::Energy); };
	  CHECK(begin(true)>0); CHECK(begin(false)==0); }
	// the cabinet's test menu: "exit" is noticed, and nothing before that
	{ PadInput q; q.test=true; e.ResetGame(); e.RunFrames(400,PadInput{}); e.RunFrames(60,q); auto tap=[&](bool& b){b=true;e.RunFrames(6,q);b=false;e.RunFrames(8,q);}; for(int i=0;i<6;i++)tap(q.start[1]); CHECK(!e.testMenuDone); tap(q.gun[0].trigger); e.RunFrames(80,q); CHECK(e.testMenuDone); e.testMenuDone=false; e.RunFrames(200,PadInput{}); CHECK(!e.testMenuDone); }
	// own music keeps the board's music quiet, and it comes back when switched off
	{ auto loud=[&]{double s=0;e.TakeAudio();for(int i=0;i<30;i++){e.RunFrames(5,PadInput{});for(float a:e.TakeAudio())s+=double(a)*double(a);}return s;}; e.SetFreePlay(true); e.ResetGame(); e.JumpToStage(4); e.RunFrames(400,p); e.SetOwnMusic(0xffff); e.RunFrames(60,p); const double off=loud(); e.SetOwnMusic(0); e.RunFrames(20,p); const double on=loud(); std::printf("      sound without %.1f, with %.1f\n",off,on); CHECK(on>off*1.5); }
	e.JumpToStage(5); CHECK(rd(map::Stage)==5); e.RunFrames(1500,p);
	// aiming reaches the game
	e.JumpToStage(1); p.gun[0].x=1;p.gun[0].y=0.5f; p.gun[0].trigger=true;e.RunFrames(300,p); std::printf("      gun x %d\n",rd(map::Player[0]+map::player::GunX)); CHECK(std::abs(rd(map::Player[0]+map::player::GunX)-399)<=1);p.gun[0].trigger=false; p.gun[0].x=0.5f;
	// infinite gun power / rockets
	e.WithMachine([&](YUnit&,auto&){e.cheats={};}); p.gun[0].trigger=true; e.RunFrames(60,p); CHECK(rd(map::Player[0]+map::player::GunPower)<200);
	e.WithMachine([&](YUnit&,auto&){e.cheats.player[0].gunPower=true;e.cheats.player[0].rockets=true;}); e.RunFrames(30,p); CHECK(rd(map::Player[0]+map::player::GunPower)>=210); p.gun[0].trigger=false;
	for(int i=0;i<4;i++){p.gun[0].bomb=true;e.RunFrames(8,p);p.gun[0].bomb=false;e.RunFrames(8,p);} CHECK(rd(map::Player[0]+map::player::Rockets)>=24);
	e.WithMachine([&](YUnit&,auto&){e.cheats.credits99=true;}); e.RunFrames(5,p); e.WithMachine([&](YUnit&,auto&b){CHECK(b.Credits()==99);});
	{ long lit=0; for(int i=0;i<3;i++)e.RunFrames(1,p); for(auto&f:e.Poll().fresh)for(int y=0;y<f->height;y++)for(int x=0;x<f->width;x++)lit+=f->pal[f->pix[size_t(y*512+x)]&0xfff]!=0; CHECK(lit>50000); }
	// a coin key held for a second still counts as exactly one coin
	{ e.WithMachine([&](YUnit&,auto&){e.cheats={};}); int c0=0,c1=0; e.WithMachine([&](YUnit&,auto&b){c0=b.Credits();}); if(c0>=20){e.WithMachine([&](YUnit&h,auto&){h.cmos[map::CmosCredits]=3;h.cmos[map::CmosCreditsCheck]=0xfc;});c0=3;} p.coin[0]=true;e.RunFrames(55,p);p.coin[0]=false;e.RunFrames(30,p); e.WithMachine([&](YUnit&,auto&b){c1=b.Credits();}); CHECK(c1==c0+1); }
	// energy: idle player dies without, survives with the cheat
	e.WithMachine([&](YUnit&,auto&){e.cheats={};}); e.JumpToStage(1); e.RunFrames(3500,p); CHECK(rd(map::Player[0]+map::player::Energy)<60);
	e.WithMachine([&](YUnit&,auto&){e.cheats.player[0].energy=true;}); e.JumpToStage(1); e.RunFrames(3500,p); CHECK(rd(map::Player[0]+map::player::Energy)>80);
	// vehicles
	{int r=idle(3,false,16000);std::printf("      stage 3 unprotected ends in %d after %llu ticks\n",r,(unsigned long long)e.ticks.load());CHECK(r==23);}; CHECK(idle(3,true,14000)==4); CHECK(idle(6,false,3000)==26); CHECK(idle(6,true,9000)==7);
	// aiming in the margins: reaches the game, scores there, and is off when the option or widescreen is off
	{ auto score=[&]{int s=0;e.WithMachine([&](YUnit&,auto&b){s=int(b.template Read<uint32_t>(map::Player[0]+0x40).value_or(0));});return s;}; auto gx=[&]{return int(int16_t(rd(map::Player[0]+map::player::GunX)));};
	  GraphicsConfig w=GraphicsConfig::Make(Preset::UltraModern); w.aspect=AspectMode::Ultra21x9; e.SetGraphics(w); e.WithMachine([&](YUnit&,auto&){e.cheats={};e.cheats.player[0].energy=e.cheats.player[0].gunPower=true;});
	  auto volley=[&](int stage,bool right){ e.JumpToStage(stage); e.RunFrames(500,p); const int s0=score(); unsigned r=1; for(int i=0;i<300;i++){ r=r*1103515245u+12345u; const float d=float((r>>16)%130+12)/400; p.gun[0].x=right?1+d:-d; p.gun[0].y=0.25f+float((r>>8)%150)/255; p.gun[0].trigger=true;e.RunFrames(7,p);p.gun[0].trigger=false;e.RunFrames(1,p); } return score()-s0; };
	  // score comes from kills, so use levels with soldiers that go down quickly
	  for(int st:{2,5})for(bool right:{false,true}){const int d=volley(st,right);std::printf("      stage %d %s margin: %d points\n",st,right?"right":"left",d);CHECK(d>0);}
	  auto aim=[&](float x){p.gun[0].x=x;p.gun[0].trigger=true;e.RunFrames(20,p);p.gun[0].trigger=false;return gx();};
	  e.JumpToStage(1); e.RunFrames(400,p); CHECK(aim(-0.38f)==-152); CHECK(aim(5)==551); CHECK(std::abs(aim(0.5f)-200)<=1); w.aspect=AspectMode::Wide16x9; e.SetGraphics(w); CHECK(aim(5)==467); CHECK(aim(-5)==-68);
	  w.edgeAim=false; e.SetGraphics(w); CHECK(std::abs(aim(5)-399)<=1); CHECK(aim(-5)>=0&&gx()<=1); w.edgeAim=true; w.aspect=AspectMode::Arcade4x3; e.SetGraphics(w); CHECK(std::abs(aim(5)-399)<=1); CHECK(!GraphicsConfig::Make(Preset::Purist1991).edgeAim); p.gun[0]={}; }
	// widescreen: list extends beyond the playfield, and 4:3 restores the original clip window
	GraphicsConfig g=GraphicsConfig::Make(Preset::UltraModern); e.SetGraphics(g); e.WithMachine([&](YUnit&,auto&){e.cheats={};}); e.JumpToStage(1); e.RunFrames(900,p);
	SceneBuilder sb; int lo=999,hi=0; for(int i=0;i<60;i++){e.RunFrames(1,p);for(auto&f:e.Poll().fresh)sb.Push(f);for(auto&s:sb.Build(0.5f,g)){lo=std::min(lo,int(s.x));hi=std::max(hi,int(s.x+s.w));}} std::printf("      sprite range %d..%d\n",lo,hi); CHECK(lo<=-68); CHECK(hi>=468);
	e.SetGraphics(GraphicsConfig::Make(Preset::Purist1991)); e.RunFrames(3,p); CHECK(rd(map::ClipX0)==0); CHECK(rd(map::ClipX1)==400);
	// replacement pictures: the muzzle flash of level 1, upright, cropped, and upside down
	{ constexpr HdImage whole{0x3d0f10,96,114}, half{0x3d0f10,96,98}; auto is=[](std::optional<HdPart> q,int row,int col,int rows){return q&&q->row==row&&q->col==col&&q->rows==rows;};
	  CHECK(is(FindPart(whole,0x3d0f10,96,114,96),0,0,114)); CHECK(is(FindPart(whole,0x3d0f38,56,98,96),0,40,98)); CHECK(is(FindPart(whole,0x3d3970,96,98,-96),113,0,98)); CHECK(is(FindPart(half,0x3d3970,96,98,-96),113,0,82));
	  CHECK(is(FindPart(whole,0x3d0f10+96*5,96,109,96),5,0,109)); CHECK(!FindPart(whole,0x3d39d0,36,38,36)); CHECK(!FindPart(whole,0x3d39d0,96,98,96)); CHECK(!FindPart(whole,0x3d0f38,60,98,96)); CHECK(!FindPart(half,0x3d3970,96,16,-96));
	  const auto images=FindImages(roms.main,YUnit(roms).gfx.size()); CHECK(images.size()>1000); CHECK(WholeImage(images,Blit{0x3d0f38,452,157,56,98,96,0,0,0x12})==whole); CHECK(WholeImage(images,Blit{0x3d3970,459,157,49,98,-96,0,0,0x22})==whole);
	  e.WithMachine([&](YUnit&,auto&){e.cheats={};for(auto& q:e.cheats.player)q.energy=true;}); for(int st:{1,2,4}){ e.JumpToStage(st); int n=0,known=0; for(int k=0;k<40;k++){e.RunFrames(30,p);for(auto&f:e.Poll().fresh)for(auto&b:f->blits)if(!(b.cmd&12)){n++;const auto w=WholeImage(images,b);if(w){const auto q=FindPart(*w,b.gfx,b.w,b.h,b.rowbytes);known+=q&&q->rows==b.h;}}}
	    std::printf("      stage %d: whole image known for %d of %d blits\n",st,known,n); CHECK(n>1000&&known>=n*99/100); } e.WithMachine([&](YUnit&,auto&){e.cheats={};}); }
	// config round trip
	{ Config a; a.gfx=GraphicsConfig::Make(Preset::Purist1991); a.gfx.crt=true; a.gfx.scanlines=0.7f; a.game.freePlay=false; a.input.Bind(PadFire,1u<<9); a.input.guns[1].id="x"; a.input.guns[1].x0=-0.5f; a.music.source=MusicSource::Genesis; a.music.genesis.files[3]="c.mp3"; const auto f=std::filesystem::temp_directory_path()/"t2_cfg.json"; CHECK(a.Save(f).has_value()); auto b=Config::Load(f); CHECK(b&&b->gfx.crt&&b->gfx.scanlines==0.7f&&!b->game.freePlay&&b->input.binds==a.input.binds&&b->input.guns[1].id=="x"&&b->input.guns[1].x0==-0.5f&&b->music.source==MusicSource::Genesis&&b->music.genesis.files[3]=="c.mp3"&&GraphicsConfig{}.vsync&&b->gfx.aspect==AspectMode::Arcade4x3); std::ofstream(f)<<"{kapot"; CHECK(!Config::Load(f)); }
	// scanner finds the energy variable the way a developer would
	{ RamWatch w; e.WithMachine([&](YUnit&,auto&){e.cheats={};}); e.JumpToStage(1); e.RunFrames(300,p); e.WithMachine([&](YUnit&,auto&b){w.Begin(b.Ram(),RamWatch::Width::U16);w.Narrow(b.Ram(),RamWatch::Filter::EqualTo,100);}); int last=100;
	  for(int i=0;i<400&&w.Hits().size()>1;i++){e.RunFrames(20,p);int now=rd(map::Player[0]+map::player::Energy);e.WithMachine([&](YUnit&,auto&b){w.Narrow(b.Ram(),now<last?RamWatch::Filter::Decreased:RamWatch::Filter::Unchanged);});last=now;if(now<70)break;}
	  bool found=false;for(auto o:w.Hits())found|=RamWatch::ToBitAddr(o)==map::Player[0]+map::player::Energy; std::printf("      scanner: %zu candidates left\n",w.Hits().size()); CHECK(found&&w.Hits().size()<10); }
	std::printf("%s (%d failed)\n",fails?"FAILED":"ALL PASSED",fails); return fails!=0;
}
