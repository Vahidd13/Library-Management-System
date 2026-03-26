#include <iostream>

#include "Actor.h"
#include "Episode.h"
#include "Exception.h"

int main() {
    try {
        std::cout << "Creating valid Actor..." << std::endl;
        Actor actor("Bryan", "Cranston", 1956);
        std::cout << actor << std::endl;

        std::cout << "Creating valid Episode..." << std::endl;
        Episode episode(1, 1, "Pilot", false);
        episode.print_json();
        std::cout << std::endl;

        std::cout << "Marking episode as watched..." << std::endl;
        episode.set_watched(true);
        episode.print_json();
        std::cout << std::endl;

        std::cout << "Creating invalid Actor..." << std::endl;
        Actor badActor("", "Smith", 2000); 
        std::cout << badActor << std::endl;
    }
    catch (const Exception& e) {
        std::cout << "Exception caught!" << std::endl;
        std::cout << "Code: " << e.code << std::endl;
        std::cout << "Message: " << e.text << std::endl;
    }

    try {
        std::cout << "Creating invalid Episode..." << std::endl;
        Episode badEpisode(0, 1, "", false); 
        badEpisode.print_json();
        std::cout << std::endl;
    }
    catch (const Exception& e) {
        std::cout << "Exception caught!" << std::endl;
        std::cout << "Code: " << e.code << std::endl;
        std::cout << "Message: " << e.text << std::endl;
    }

    return 0;
}