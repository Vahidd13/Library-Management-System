#ifndef LIBRARY_H_
#define LIBRARY_H_

#include <memory>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "Actor.h"
#include "Episode.h"
#include "Exception.h"
#include "Movie.h"
#include "Series.h"
#include "Storage.h"

/**
 * @brief Error code used for library-level exceptions.
 */
constexpr int LIB_ERR_CODE = 3;

/**
 * @brief Service layer for managing titles stored in the database.
 *
 * The Library class provides higher-level operations for application logic.
 * It acts as an intermediate layer between the user interface and the
 * underlying storage/database representation.
 */
class Library {
private:
    /**
     * @brief Container holding all stored titles.
     */
    database_t database_;

    /**
     * @brief Next available identifier for a newly created title.
     */
    int next_id_;

    /**
     * @brief Finds a mutable title pointer by its identifier.
     *
     * @param id Identifier of the title.
     * @return Shared pointer to the title if found.
     * @throws Exception If no title with the given identifier exists.
     */
    std::shared_ptr<Title> find_ptr_by_id(int id) const;

public:
    /**
     * @brief Constructs an empty library.
     */
    Library() = default;

    /**
     * @brief Returns mutable access to the underlying database container.
     *
     * @return Reference to the database container.
     */
    database_t& data();

    /**
     * @brief Returns read-only access to the underlying database container.
     *
     * @return Constant reference to the database container.
     */
    const database_t& data() const;

    /**
     * @brief Recomputes the next available identifier from current data.
     *
     * This function should be used after importing or replacing the database
     * so that newly added titles receive a valid unique identifier.
     */
    void rebuild_next_id();

    /**
     * @brief Returns the next identifier that will be assigned to a new title.
     *
     * @return Next available title identifier.
     */
    int next_id() const;

    /**
     * @brief Adds a new movie to the library.
     *
     * @param name Movie title name.
     * @param year Release year.
     * @param genre Movie genre.
     * @param rating Rating value.
     * @param watched Watched state.
     * @param actors Set of actors appearing in the movie.
     * @param length Optional movie length in minutes.
     * @return Identifier assigned to the newly added movie.
     */
    int add_movie(std::string name,
                  int year,
                  std::string genre,
                  int rating,
                  bool watched,
                  std::set<Actor> actors,
                  std::optional<int> length);

    /**
     * @brief Adds a new series to the library.
     *
     * @param name Series title name.
     * @param year Release year.
     * @param genre Series genre.
     * @param rating Rating value.
     * @param watched Watched state.
     * @param actors Set of actors appearing in the series.
     * @param episodes List of episodes belonging to the series.
     * @return Identifier assigned to the newly added series.
     */
    int add_series(std::string name,
                   int year,
                   std::string genre,
                   int rating,
                   bool watched,
                   std::set<Actor> actors,
                   std::vector<Episode> episodes);

    /**
     * @brief Removes a title by its identifier.
     *
     * @param id Identifier of the title to remove.
     * @return True if a title was removed, false otherwise.
     */
    bool remove_by_id(int id);

    /**
     * @brief Returns a read-only title by its identifier.
     *
     * @param id Identifier of the title.
     * @return Shared pointer to constant title.
     * @throws Exception If no title with the given identifier exists.
     */
    std::shared_ptr<const Title> get_by_id(int id) const;

    /**
     * @brief Returns a mutable title by its identifier.
     *
     * @param id Identifier of the title.
     * @return Shared pointer to title.
     * @throws Exception If no title with the given identifier exists.
     */
    std::shared_ptr<Title> get_by_id(int id);

    /**
     * @brief Updates the name of a title.
     *
     * @param id Identifier of the title.
     * @param name New title name.
     */
    void set_name(int id, std::string name);

    /**
     * @brief Updates the release year of a title.
     *
     * @param id Identifier of the title.
     * @param year New release year.
     */
    void set_year(int id, int year);

    /**
     * @brief Updates the genre of a title.
     *
     * @param id Identifier of the title.
     * @param genre New genre.
     */
    void set_genre(int id, std::string genre);

    /**
     * @brief Updates the rating of a title.
     *
     * @param id Identifier of the title.
     * @param rating New rating value.
     */
    void set_rating(int id, int rating);

    /**
     * @brief Updates the watched state of a title.
     *
     * @param id Identifier of the title.
     * @param watched New watched state.
     */
    void set_watched(int id, bool watched);

    /**
     * @brief Replaces the actor set of a title.
     *
     * @param id Identifier of the title.
     * @param actors New actor set.
     */
    void set_actors(int id, std::set<Actor> actors);

    /**
     * @brief Updates the length of a movie.
     *
     * @param id Identifier of the movie.
     * @param length New optional length in minutes.
     * @throws Exception If the title is not a movie.
     */
    void set_movie_length(int id, std::optional<int> length);

    /**
     * @brief Adds an episode to a series.
     *
     * @param series_id Identifier of the series.
     * @param episode Episode to add.
     * @throws Exception If the title is not a series.
     */
    void add_episode(int series_id, Episode episode);

    /**
     * @brief Updates the watched state of a specific episode in a series.
     *
     * @param series_id Identifier of the series.
     * @param season Season number of the episode.
     * @param episode_number Episode number within the season.
     * @param watched New watched state.
     * @return True if the episode was found and updated, false otherwise.
     */
    bool mark_episode_watched(int series_id, int season, int episode_number, bool watched);

    /**
     * @brief Finds titles whose name contains the given text.
     *
     * @param text Text fragment to search for.
     * @return List of matching titles.
     */
    std::vector<std::shared_ptr<const Title>> find_name_contains(const std::string& text) const;

    /**
     * @brief Returns titles having the given genre.
     *
     * @param genre Genre to match.
     * @return List of matching titles.
     */
    std::vector<std::shared_ptr<const Title>> filter_genre(const std::string& genre) const;

    /**
     * @brief Returns titles with year in the given half-open interval.
     *
     * The interval includes begin_inclusive and excludes end_exclusive.
     *
     * @param begin_inclusive Lower year bound, inclusive.
     * @param end_exclusive Upper year bound, exclusive.
     * @return List of matching titles.
     */
    std::vector<std::shared_ptr<const Title>> filter_year_range(int begin_inclusive, int end_exclusive) const;

    /**
     * @brief Returns titles with rating in the given inclusive interval.
     *
     * @param min_inclusive Lower rating bound, inclusive.
     * @param max_inclusive Upper rating bound, inclusive.
     * @return List of matching titles.
     */
    std::vector<std::shared_ptr<const Title>> filter_rating_range(int min_inclusive, int max_inclusive) const;

    /**
     * @brief Returns titles filtered by watched state.
     *
     * @param watched Watched state to match.
     * @return List of matching titles.
     */
    std::vector<std::shared_ptr<const Title>> filter_watched(bool watched) const;
};

#endif