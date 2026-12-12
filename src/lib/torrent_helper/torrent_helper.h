#include "libtorrent/session.hpp"

lt::torrent_handle start_torrent_download(lt::session& session, const std::string& url, const std::string& download_path, const std::string& download_type);
