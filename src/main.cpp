#include "Movie.h"
#include "Series.h"
#include "Actor.h"
#include "Episode.h"

#include <set>
#include <vector>

int main() {
    std::set<Actor> movie_actors{
        Actor("Leonardo", "DiCaprio", 1974),
        Actor("Joseph", "Gordon-Levitt", 1981)
    };

    Movie movie(
        1,
        "Inception",
        2010,
        "Sci-Fi",
        9,
        true,
        movie_actors,
        148
    );

    std::set<Actor> series_actors{
        Actor("Bryan", "Cranston", 1956),
        Actor("Aaron", "Paul", 1979)
    };

    std::vector<Episode> episodes{
        Episode(1, 1, "Pilot", true),
        Episode(1, 2, "Cat's in the Bag...", false)
    };

    Series series(
        2,
        "Breaking Bad",
        2008,
        "Drama",
        10,
        false,
        series_actors,
        episodes
    );

    movie.print_json();
    std::cout << "\n\n";

    series.print_json();
    std::cout << '\n';

    return 0;
}