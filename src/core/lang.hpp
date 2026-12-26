// lang.hpp - the two languages of the program. English is the default; Dutch is a choice in the F1 menu.
#pragma once
namespace t2 {
inline bool g_dutch=false;
[[nodiscard]] inline const char* tr(const char* en,const char* nl){ return g_dutch?nl:en; }
}
