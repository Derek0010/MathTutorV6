 /*
 *Program......: MathTutorV6
 *Programmer(s)..: Bryce Keller and Derek Nelson
 *Date.........: 2026.12.6
 *Section......: 10:00 AM
 *GitHub Repo..: https://github.com/Derek0010/MathTutorV6
 *Description..: This is a easy math tutor for children.
 *      * Welcome the user with their name from input
 *      * Ask a math question with random numbers and random operator
 *      * user has 3 attempts to correctly answer or the correct answer is given
 *      * allQuestions start at level one and user can level up if 3 are correct
 *      * allQuestions will level down if 3 are incorrect
 *      * leveling up or down changes the range by a fixed amount, 10
 *      * asks user if they would like to continue after each correct question or after no attempts left
 *      * Displays a report of each question, what level they were, and their attempts
 *      * Also displays total allQuestions, total correct/incorrect, and average
 *      * Has saving and loading functionality to file MathTutorData.txt
 */

#include <iostream> //allows for cin cout
#include <string> // for the get line
#include <ctime> //allows to use time() function for rand
#include <vector> //allows vector functions
#include <iomanip> //need for setw
#include <ranges>

#include "math_tutor.h" // header file with all the math tutor prototypes

using namespace std;

int main() {
    vector<vector<int>> allQuestions; // 2D vector to store the # of allQuestions

    // declare and initialize variables
    string userName = "unknown";
    string userInput = "?"; // answer for Y/N continue for another math question
    int totalCorrect = 0;
    int totalIncorrect = 0;
    int mathLevel = 1;

    //seed random method using time
    srand(time(0));

    DisplayProgramIntro();
    userName = GetUserName();

    try {
        mathLevel = LoadPreviousGame(userName, allQuestions);
    } catch (runtime_error& e) {
        cout << endl;
        cout << e.what() << endl;
    }

    //start of the do while main loop for each question
    do //while (userInput =="yes"||userInput =="y");
    {

        vector<int> currentQuestion;

        try {
            currentQuestion = GenerateRandomQuestion(mathLevel);
        } catch (runtime_error& e) {
            cout << endl;
            cout << e.what() << endl;
            return -1;
        }


        bool isCorrect = GiveThreeAttempts(userName, currentQuestion);

        if (isCorrect) {
            totalCorrect++;
        } else {
            totalIncorrect++;
        }

        // adds the elements from the vector currentQuestion into the allQuestions vector
        allQuestions.push_back(currentQuestion);

        CheckForLevelChange(totalCorrect, totalIncorrect, mathLevel);

        getline(cin, userInput); //clears the input buffer

        userInput = AskYesOrNoQuestion(userName + ", do you want another question?");

    } while (userInput == "yes" || userInput == "y"); //end of do while loop

    DisplaySummaryReport(allQuestions);
    try {
        SaveCurrentGame(userName, allQuestions);
    } catch (runtime_error& e) {
        cout << endl;
        cout << e.what() << endl;
    }

    //display program closer message
    cout << "Way to go! Thanks for playing!" << endl;

    return 0; //ends main function
 } // End of main


