#include <iostream>
#include <sstream>

#include "Database.h"
#include "Storage.h"

int main() {
    database_t db;

    std::istringstream input(
        "MOVIE;1;Inception;2010;Sci-Fi;9;1;Leonardo DiCaprio 1974;148\n"
        "SERIES;2;Dark;2017;Sci-Fi;9;0;Louis Hofmann 1997;S1E1|Secrets|1,S1E2|Lies|0\n"
    );

    try {
        Database::import(input, db);

        std::cout << "Imported titles: " << db.size() << '\n';
        Database::export_to(std::cout, db);
    } catch (const Exception& e) {
        std::cout << "Error: " << e.text << '\n';
    }

    return 0;
}