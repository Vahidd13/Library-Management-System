#include <iostream>
#include <set>
#include <vector>

#include "Library.h"

int main() {
    Library lib;

    std::set<Actor> movie_actors{
        Actor("Keanu", "Reeves", 1964),
        Actor("Laurence", "Fishburne", 1961)
    };

    std::set<Actor> series_actors{
        Actor("Bryan", "Cranston", 1956),
        Actor("Aaron", "Paul", 1979)
    };

    int movie_id = lib.add_movie("The Matrix", 1999, "Sci-Fi", 9, true, movie_actors, 136);

    std::vector<Episode> episodes{
    Episode(1, 1, "Pilot", false),
    Episode(1, 2, "Cat's in the Bag...", false)
    };


    int series_id = lib.add_series("Breaking Bad", 2008, "Drama", 10, false, series_actors, episodes);

    std::cout << "Next id: " << lib.next_id() << '\n';
    std::cout << "Movie id: " << movie_id << '\n';
    std::cout << "Series id: " << series_id << '\n';

    lib.set_name(movie_id, "The Matrix Reloaded");
    lib.set_watched(series_id, true);
    lib.mark_episode_watched(series_id, 1, 1, true);
    lib.add_episode(series_id, Episode(1, 3, "...And the Bag's in the River", false));

    std::cout << "\nAll titles:\n";
    for (const auto& title : lib.data()) {
        std::cout << "Id: " << title->id()
                  << ", Name: " << title->name()
                  << ", Year: " << title->year()
                  << ", Genre: " << title->genre()
                  << ", Rating: " << title->rating()
                  << ", Watched: " << (title->watched() ? "yes" : "no")
                  << '\n';
    }

    std::cout << "\nSearch by name contains 'matrix':\n";
    for (const auto& title : lib.find_name_contains("matrix")) {
        std::cout << title->name() << '\n';
    }

    std::cout << "\nWatched titles:\n";
    for (const auto& title : lib.filter_watched(true)) {
        std::cout << title->name() << '\n';
    }

    auto series_ptr = std::dynamic_pointer_cast<Series>(lib.get_by_id(series_id));
    if (series_ptr) {
        std::cout << "\nEpisodes in " << series_ptr->name() << ":\n";
        for (const auto& ep : series_ptr->episodes()) {
            std::cout << "S" << ep.season()
                      << "E" << ep.number()
                      << " - " << ep.name()
                      << " - watched: " << (ep.watched() ? "yes" : "no")
                      << '\n';
        }
    }

    return 0;
}