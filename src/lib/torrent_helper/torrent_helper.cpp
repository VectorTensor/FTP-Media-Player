#include "lib/config/config.h"


#include "libtorrent/magnet_uri.hpp"
#include "libtorrent/session.hpp"

lt::torrent_handle start_torrent_download(lt::session& session, const std::string& url, const std::string& download_path, const std::string& download_type) {
    lt::add_torrent_params atp = lt::parse_magnet_uri(url);
    const std::string base_name = config::get_env_or("CFG_ANIME_PATH", "/tmp/data/anime/");
    const std::string manga_name = config::get_env_or("CFG_MANGA_PATH", "/tmp/data/manga/");
    const std::string comic_name = config::get_env_or("CFG_COMIC_PATH", "/tmp/data/comic/");
    const std::string ln_name = config::get_env_or("CFG_LN_PATH", "/tmp/data/light novel/");

    const bool is_blank = std::all_of(download_path.begin(), download_path.end(),
    [](unsigned char c) { return std::isspace(c); });
    std::ostringstream oss;
    if (download_type == "manga"){
      oss << manga_name;
    }
    else if (download_type == "comic_name") {
      oss << comic_name;
    }
    else{
      oss << base_name;
    }
    if (!is_blank) {
        oss << download_path;
    }
    std::cout<<"downloadd to : "<<oss.str()<<std::endl;
    atp.save_path = oss.str();
    atp.flags = atp.flags
              & ~lt::torrent_flags::auto_managed   // don't let libtorrent's queue manage it
              & ~lt::torrent_flags::paused;
    lt::torrent_handle h = session.add_torrent(atp);

    return h;
}
