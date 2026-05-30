#include <iostream>
#include <fstream>   // lets us save and open files
#include <vector>    // lets us make a list of things
#include <string>
#include <cstdlib>
#include <ctime>

// these are our function names. we write them here so the computer
// knows they exist before we use them down below.
// the & means use the real variable, not a copy
void loadPet(int &hunger, int &happiness, int &age);
void savePet(int hunger, int happiness, int age);
void checkStatus(int hunger, int happiness, int age, const std::vector<std::string>& moods);


// saves the pet's stats to a file so we can load them next time
void savePet(int hunger, int happiness, int age) {
    std::ofstream outFile("pet_save.txt"); // open the file to write
    if (outFile.is_open()) {
        // write each number on its own line
        outFile << hunger << "\n" << happiness << "\n" << age;
        outFile.close();
        std::cout << "\n[pet saved to pet_save.txt]\n";
    } else {
        std::cout << "\n[couldn't save]\n";
    }
}

// shows how the pet is doing
void checkStatus(int hunger, int happiness, int age, const std::vector<std::string>& moods) {
    std::cout << "\n====================================\n";
    std::cout << "PET STATUS (Age: " << age << " days)\n";
    std::cout << "Hunger: " << hunger << "/100 | Happiness: " << happiness << "/100\n";
    
    // pick a random mood from the list
    int randomIdx = rand() % moods.size();
    std::cout << "Your pet " << moods[randomIdx] << "\n";
    
    // warnings if the stats get bad
    if (hunger >= 80) {
        std::cout << "WARNING: Your pet is starving!\n";
    }
    if (happiness <= 20) {
        std::cout << "WARNING: Your pet is very sad!\n";
    }
    std::cout << "====================================\n";
}

// opens the save file and grabs the pet's stats from last time
void loadPet(int &hunger, int &happiness, int &age) {
    std::ifstream inFile("pet_save.txt"); // open the file to read
    if (inFile.is_open()) {
        // read the three numbers in the same order we saved them
        inFile >> hunger >> happiness >> age;
        inFile.close();
        std::cout << "[loaded your saved pet]\n\n";
    } else {
        // no save file yet, so just start fresh
        std::cout << "[no save file found. starting a new pet]\n\n";
    }
}


int main() {
    // makes the random numbers actually random each time we run the game
    srand(time(0));

    // pet's stats start in the middle
    int hunger = 50;
    int happiness = 50;
    int age = 0;

    // a list of random things the pet might be doing
    std::vector<std::string> petMoods = {
        "is looking around.",
        "is taking a nap.",
        "wants to dance.",
        "is running in circles."
    };

    // try to load the pet from last time
    loadPet(hunger, happiness, age);

    std::cout << "--- Welcome to CyberPet! ---\n";
    
    int choice = 0;
    
    // keep the game going until the player picks save and quit
    while (choice != 4) {
        checkStatus(hunger, happiness, age, petMoods);
        
        // show the menu
        std::cout << "\nWhat would you like to do?\n";
        std::cout << "1. Feed Pet\n";
        std::cout << "2. Play with Pet\n";
        std::cout << "3. Wait (Let time pass)\n";
        std::cout << "4. Save and Quit\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;

        // check what the player picked
        if (choice == 1) {
            // feeding makes hunger go down and happiness go up a little
            // the ? : part just makes sure hunger doesn't drop below 0
            hunger = (hunger < 20) ? 0 : hunger - 20;
            happiness += 5;
            std::cout << "\nYou fed your pet! Hunger decreased.\n";
        } 
        else if (choice == 2) {
            // playing makes the pet happy but also hungry
            happiness += 20;
            hunger += 10;
            std::cout << "\nYou played with your pet! Happiness increased.\n";
        } 
        else if (choice == 3) {
            // waiting makes the pet older, hungrier, and sadder
            hunger += 15;
            happiness -= 10;
            age += 1;
            std::cout << "\nTime passes... Your pet aged up and grew hungrier.\n";
        }
        else if (choice == 4) {
            // save the pet to the file before quitting
            savePet(hunger, happiness, age);
        }
        else {
            std::cout << "\nInvalid option. Try again.\n";
        }

        // stop the stats from going above 100 or below 0
        if (hunger > 100) hunger = 100;
        if (happiness < 0) happiness = 0;
        if (happiness > 100) happiness = 100;
    }

    std::cout << "Goodbye!\n";
    return 0;
}

