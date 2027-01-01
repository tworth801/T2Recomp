// Music - plays the player's own files (mp3, flac, wav) instead of the music of the arcade board.
#pragma once
#include "EngineConfig.hpp"
#include <SDL3/SDL.h>
#include <filesystem>
#include <memory>
#include <set>
#include <string>
#include <vector>
namespace t2 {
class Music {
public:
	explicit Music(std::filesystem::path data); ~Music();
	void Close();                                              // before SDL_Quit
	void Refresh(const MusicConfig& c);                        // after a change of settings or files: which moment gets which file
	void Update(int slot,bool paused,float gain,float dt);     // once per frame
	[[nodiscard]] uint32_t Slots() const;                      // bit n: moment n has a file that plays
	[[nodiscard]] const std::filesystem::path& File(int slot) const { return file_[size_t(slot)]; }
	[[nodiscard]] const std::vector<std::filesystem::path>& Folder() const { return list_; }   // the files in the chosen folder
	[[nodiscard]] std::filesystem::path FolderPath(const MusicConfig& c) const;
	std::string problem;                                       // a file that could not be played; the caller shows and clears it
private:
	struct Source; void Open(const std::filesystem::path& p);
	static void SDLCALL Fill(void* self,SDL_AudioStream* st,int more,int total);
	std::filesystem::path data_; std::array<std::filesystem::path,MusicSlots> file_; std::vector<std::filesystem::path> list_; std::set<std::filesystem::path> bad_;
	SDL_AudioStream* st_=nullptr; std::unique_ptr<Source> src_; std::filesystem::path now_; float fade_=1; bool running_=false;
};
[[nodiscard]] std::filesystem::path FromUtf8(const std::string& s); [[nodiscard]] std::string ToUtf8(const std::filesystem::path& p);
}
