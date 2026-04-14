#include "Library.h"

#include <algorithm>
#include <cctype>
#include <format>
#include <utility>

static std::string to_lower_copy(const std::string& s) {
    std::string out;
    out.reserve(s.size());

    for (unsigned char ch : s) {
        out.push_back(static_cast<char>(std::tolower(ch)));
    }

    return out;
}

database_t& Library::data() {
    return database_;
}

const database_t& Library::data() const {
    return database_;
}

int Library::next_id() const {
    return next_id_;
}

std::shared_ptr<Title> Library::find_ptr_by_id(int id) const {
    for (const auto& p : database_) {
        if (p && p->id() == id) {
            return p;
        }
    }
    return nullptr;
}

std::shared_ptr<const Title> Library::get_by_id(int id) const {
    auto p = find_ptr_by_id(id);
    if (!p) {
        throw Exception{LIB_ERR_CODE, std::format("Title with id <{}> not found", id)};
    }
    return p;
}

std::shared_ptr<Title> Library::get_by_id(int id) {
    auto p = find_ptr_by_id(id);
    if (!p) {
        throw Exception{LIB_ERR_CODE, std::format("Title with id <{}> not found", id)};
    }
    return p;
}

void Library::rebuild_next_id() {
    int max_id_seen = 0;

    for (const auto& p : database_) {
        if (p && p->id() > max_id_seen) {
            max_id_seen = p->id();
        }
    }

    next_id_ = max_id_seen + 1;

    if (next_id_ < 1) {
        next_id_ = 1;
    }
}

int Library::add_movie(std::string name,
                       int year,
                       std::string genre,
                       int rating,
                       bool watched,
                       std::set<Actor> actors,
                       std::optional<int> length) {
    int id = next_id_++;

    database_.emplace_back(std::make_shared<Movie>(
        id,
        std::move(name),
        year,
        std::move(genre),
        rating,
        watched,
        std::move(actors),
        length
    ));

    return id;
}

int Library::add_series(std::string name,
                        int year,
                        std::string genre,
                        int rating,
                        bool watched,
                        std::set<Actor> actors,
                        std::vector<Episode> episodes) {
    int id = next_id_++;

    database_.emplace_back(std::make_shared<Series>(
        id,
        std::move(name),
        year,
        std::move(genre),
        rating,
        watched,
        std::move(actors),
        std::move(episodes)
    ));

    return id;
}

bool Library::remove_by_id(int id) {
    auto it = std::remove_if(database_.begin(),
                             database_.end(),
                             [id](const std::shared_ptr<Title>& p) {
                                 return p && p->id() == id;
                             });

    if (it == database_.end()) {
        return false;
    }

    database_.erase(it, database_.end());
    return true;
}

void Library::set_name(int id, std::string name) {
    auto p = find_ptr_by_id(id);
    if (!p) {
        throw Exception{LIB_ERR_CODE, std::format("Title with id <{}> not found", id)};
    }

    p->set_name(std::move(name));
}

void Library::set_year(int id, int year) {
    auto p = find_ptr_by_id(id);
    if (!p) {
        throw Exception{LIB_ERR_CODE, std::format("Title with id <{}> not found", id)};
    }

    p->set_year(year);
}

void Library::set_genre(int id, std::string genre) {
    auto p = find_ptr_by_id(id);
    if (!p) {
        throw Exception{LIB_ERR_CODE, std::format("Title with id <{}> not found", id)};
    }

    p->set_genre(std::move(genre));
}

void Library::set_rating(int id, int rating) {
    auto p = find_ptr_by_id(id);
    if (!p) {
        throw Exception{LIB_ERR_CODE, std::format("Title with id <{}> not found", id)};
    }

    p->set_rating(rating);
}

void Library::set_watched(int id, bool watched) {
    auto p = find_ptr_by_id(id);
    if (!p) {
        throw Exception{LIB_ERR_CODE, std::format("Title with id <{}> not found", id)};
    }

    p->set_watched(watched);
}

void Library::set_actors(int id, std::set<Actor> actors) {
    auto p = find_ptr_by_id(id);
    if (!p) {
        throw Exception{LIB_ERR_CODE, std::format("Title with id <{}> not found", id)};
    }

    p->set_actors(std::move(actors));
}

void Library::set_movie_length(int id, std::optional<int> length) {
    auto p = find_ptr_by_id(id);
    if (!p) {
        throw Exception{LIB_ERR_CODE, std::format("Title with id <{}> not found", id)};
    }

    auto movie_ptr = std::dynamic_pointer_cast<Movie>(p);
    if (!movie_ptr) {
        throw Exception{LIB_ERR_CODE, std::format("Title with id <{}> is not a movie", id)};
    }

    auto updated = std::make_shared<Movie>(
        movie_ptr->id(),
        movie_ptr->name(),
        movie_ptr->year(),
        movie_ptr->genre(),
        movie_ptr->rating(),
        movie_ptr->watched(),
        movie_ptr->actors(),
        length
    );

    for (auto& slot : database_) {
        if (slot && slot->id() == id) {
            slot = std::move(updated);
            return;
        }
    }
}

void Library::add_episode(int series_id, Episode episode) {
    auto p = find_ptr_by_id(series_id);
    if (!p) {
        throw Exception{LIB_ERR_CODE, std::format("Title with id <{}> not found", series_id)};
    }

    auto series_ptr = std::dynamic_pointer_cast<Series>(p);
    if (!series_ptr) {
        throw Exception{LIB_ERR_CODE, std::format("Title with id <{}> is not a series", series_id)};
    }

    series_ptr->episodes().push_back(std::move(episode));
}

bool Library::mark_episode_watched(int series_id,
                                   int season,
                                   int episode_number,
                                   bool watched) {
    auto p = find_ptr_by_id(series_id);
    if (!p) {
        throw Exception{LIB_ERR_CODE, std::format("Title with id <{}> not found", series_id)};
    }

    auto series_ptr = std::dynamic_pointer_cast<Series>(p);
    if (!series_ptr) {
        throw Exception{LIB_ERR_CODE, std::format("Title with id <{}> is not a series", series_id)};
    }

    for (auto& ep : series_ptr->episodes()) {
        if (ep.season() == season && ep.number() == episode_number) {
            ep.set_watched(watched);
            return true;
        }
    }

    return false;
}

std::vector<std::shared_ptr<const Title>> Library::find_name_contains(const std::string& text) const {
    std::vector<std::shared_ptr<const Title>> out;
    const std::string needle = to_lower_copy(text);

    for (const auto& p : database_) {
        if (!p) {
            continue;
        }

        const std::string hay = to_lower_copy(p->name());
        if (hay.find(needle) != std::string::npos) {
            out.push_back(p);
        }
    }

    return out;
}

std::vector<std::shared_ptr<const Title>> Library::filter_genre(const std::string& genre) const {
    std::vector<std::shared_ptr<const Title>> out;
    const std::string wanted = to_lower_copy(genre);

    for (const auto& p : database_) {
        if (!p) {
            continue;
        }

        if (to_lower_copy(p->genre()) == wanted) {
            out.push_back(p);
        }
    }

    return out;
}

std::vector<std::shared_ptr<const Title>> Library::filter_year_range(int begin_inclusive,
                                                                     int end_exclusive) const {
    std::vector<std::shared_ptr<const Title>> out;

    for (const auto& p : database_) {
        if (!p) {
            continue;
        }

        int y = p->year();
        if (y >= begin_inclusive && y < end_exclusive) {
            out.push_back(p);
        }
    }

    return out;
}

std::vector<std::shared_ptr<const Title>> Library::filter_rating_range(int min_inclusive,
                                                                       int max_inclusive) const {
    std::vector<std::shared_ptr<const Title>> out;

    for (const auto& p : database_) {
        if (!p) {
            continue;
        }

        int r = p->rating();
        if (r >= min_inclusive && r <= max_inclusive) {
            out.push_back(p);
        }
    }

    return out;
}

std::vector<std::shared_ptr<const Title>> Library::filter_watched(bool watched) const {
    std::vector<std::shared_ptr<const Title>> out;

    for (const auto& p : database_) {
        if (!p) {
            continue;
        }

        if (p->watched() == watched) {
            out.push_back(p);
        }
    }

    return out;
}