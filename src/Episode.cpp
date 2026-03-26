#include "Episode.h"

#include "Exception.h"
#include <format>
#include <utility>

Episode::Episode(int season, int number, const std::string& name, bool watched)
    : Episode(season, number, std::string(name), watched) {}

Episode::Episode(int season, int number, std::string&& name, bool watched)
    : season_(season), number_(number), name_(std::move(name)), watched_(watched) {
    if (season_ < MIN_SEASON || season_ > MAX_SEASON) {
        throw Exception{INPUT_ERR_CODE, "Episode season out of range"};
    }
    if (number_ < MIN_EPISODE_NO || number_ > MAX_EPISODE_NO) {
        throw Exception{INPUT_ERR_CODE, "Episode number out of range"};
    }
    if (name_.empty()) {
        throw Exception{INPUT_ERR_CODE, "Episode name cannot be empty"};
    }
}

void Episode::set_watched(bool watched) {
    watched_ = watched;
}

void Episode::print_json(std::ostream& stream) const {
    
    stream << "{ "
           << EPISODE_SEASON << ": " << season_ << ", "
           << EPISODE_NUMBER << ": " << number_ << ", "
           << EPISODE_NAME << ": \"" << name_ << "\", "
           << EPISODE_WATCHED << ": " << (watched_ ? 1 : 0)
           << " }";
}
