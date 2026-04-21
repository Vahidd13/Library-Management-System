#ifndef CLI_H_
#define CLI_H_

#include <iostream>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "Actor.h"
#include "Episode.h"
#include "Exception.h"
#include "Library.h"

/**
 * @class Cli
 * @brief Provides the command-line interface for interacting with the library.
 *
 * This class contains only static functions and is responsible for:
 * - displaying the menu,
 * - reading user input,
 * - invoking library actions,
 * - printing results and messages.
 */
class Cli {
public:
    /**
     * @brief Starts the command-line interface loop.
     *
     * Displays the menu, reads user choices, and dispatches actions
     * until the user exits the program.
     *
     * @param library Reference to the library object to operate on.
     * @param in Input stream used for reading user input.
     * @param out Output stream used for printing messages.
     */
    static void run(Library& library,
                    std::istream& in = std::cin,
                    std::ostream& out = std::cout);

private:
    /**
     * @brief Prints the main menu.
     *
     * @param out Output stream used for printing.
     */
    static void print_menu(std::ostream& out);

    /**
     * @brief Handles a single menu choice.
     *
     * Calls the corresponding action function based on the user choice.
     *
     * @param choice Menu option selected by the user.
     * @param library Reference to the library object.
     * @param in Input stream used for reading user input.
     * @param out Output stream used for printing messages.
     */
    static void handle_choice(int choice,
                              Library& library,
                              std::istream& in,
                              std::ostream& out);

    /**
     * @brief Lists all titles stored in the library.
     *
     * @param library Constant reference to the library object.
     * @param out Output stream used for printing.
     */
    static void action_list(const Library& library, std::ostream& out);

    /**
     * @brief Adds a new movie to the library.
     *
     * Reads movie fields from the user and forwards them to the library.
     *
     * @param library Reference to the library object.
     * @param in Input stream used for reading user input.
     * @param out Output stream used for printing messages.
     */
    static void action_add_movie(Library& library,
                                 std::istream& in,
                                 std::ostream& out);

    /**
     * @brief Adds a new TV series to the library.
     *
     * Reads series fields and episode data from the user and forwards
     * them to the library.
     *
     * @param library Reference to the library object.
     * @param in Input stream used for reading user input.
     * @param out Output stream used for printing messages.
     */
    static void action_add_series(Library& library,
                                  std::istream& in,
                                  std::ostream& out);

    /**
     * @brief Removes a title from the library.
     *
     * Usually removes a title by its identifier.
     *
     * @param library Reference to the library object.
     * @param in Input stream used for reading user input.
     * @param out Output stream used for printing messages.
     */
    static void action_remove(Library& library,
                              std::istream& in,
                              std::ostream& out);

    /**
     * @brief Searches for titles in the library.
     *
     * Reads search criteria from the user and prints matching results.
     *
     * @param library Reference to the library object.
     * @param in Input stream used for reading user input.
     * @param out Output stream used for printing messages.
     */
    static void action_search(Library& library,
                              std::istream& in,
                              std::ostream& out);

    /**
     * @brief Marks a title as watched.
     *
     * Usually applies to a whole movie or a whole series.
     *
     * @param library Reference to the library object.
     * @param in Input stream used for reading user input.
     * @param out Output stream used for printing messages.
     */
    static void action_mark_watched(Library& library,
                                    std::istream& in,
                                    std::ostream& out);

    /**
     * @brief Marks a single episode as watched.
     *
     * Reads series and episode identification from the user.
     *
     * @param library Reference to the library object.
     * @param in Input stream used for reading user input.
     * @param out Output stream used for printing messages.
     */
    static void action_mark_episode(Library& library,
                                    std::istream& in,
                                    std::ostream& out);

    /**
     * @brief Loads library data from a file.
     *
     * Reads a file path from the user and imports the stored data.
     *
     * @param library Reference to the library object.
     * @param in Input stream used for reading user input.
     * @param out Output stream used for printing messages.
     */
    static void action_load(Library& library,
                            std::istream& in,
                            std::ostream& out);

    /**
     * @brief Saves library data to a file.
     *
     * Reads a file path from the user and exports the library data.
     *
     * @param library Constant reference to the library object.
     * @param in Input stream used for reading user input.
     * @param out Output stream used for printing messages.
     */
    static void action_save(const Library& library,
                            std::istream& in,
                            std::ostream& out);

    /**
     * @brief Edits an existing title in the library.
     *
     * Reads the target title and updated field values from the user,
     * then applies the modifications.
     *
     * @param library Reference to the library object.
     * @param in Input stream used for reading user input.
     * @param out Output stream used for printing messages.
     */
    static void action_edit(Library& library,
                            std::istream& in,
                            std::ostream& out);

    /**
     * @brief Filters titles in the library by selected criteria.
     *
     * Criteria may include watched status, genre, year, rating,
     * or title type depending on the implementation.
     *
     * @param library Constant reference to the library object.
     * @param in Input stream used for reading filter criteria.
     * @param out Output stream used for printing matching titles.
     */
    static void action_filter(const Library& library,
                              std::istream& in,
                              std::ostream& out);

    /**
     * @brief Reads an integer value from the user.
     *
     * Re-prompts until a valid integer is entered.
     *
     * @param in Input stream used for reading.
     * @param out Output stream used for prompting.
     * @param prompt Text shown to the user before reading.
     * @return The integer value entered by the user.
     */
    static int read_int(std::istream& in,
                        std::ostream& out,
                        const std::string& prompt);

    /**
     * @brief Reads a full line of text from the user.
     *
     * @param in Input stream used for reading.
     * @param out Output stream used for prompting.
     * @param prompt Text shown to the user before reading.
     * @return The line entered by the user.
     */
    static std::string read_line(std::istream& in,
                                 std::ostream& out,
                                 const std::string& prompt);

    /**
     * @brief Reads a boolean value represented as 0 or 1.
     *
     * Re-prompts until the user enters either 0 or 1.
     *
     * @param in Input stream used for reading.
     * @param out Output stream used for prompting.
     * @param prompt Text shown to the user before reading.
     * @return true if the user entered 1, false if the user entered 0.
     */
    static bool read_bool01(std::istream& in,
                            std::ostream& out,
                            const std::string& prompt);

    /**
     * @brief Reads a set of actors from user input.
     *
     * @param in Input stream used for reading.
     * @param out Output stream used for prompting.
     * @return Set of actors entered by the user.
     */
    static std::set<Actor> read_actors(std::istream& in, std::ostream& out);

    /**
     * @brief Reads a list of episodes from user input.
     *
     * Episode season, number, title, and watched state are expected
     * to be collected by this function.
     *
     * @param in Input stream used for reading.
     * @param out Output stream used for prompting.
     * @return Vector of episodes entered by the user.
     */
    static std::vector<Episode> read_episodes(std::istream& in, std::ostream& out);
};

#endif
