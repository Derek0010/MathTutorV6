/*
*Program......: MathTutorV6
 *Programmer(s)..: Bryce Keller and Derek Nelson
 *Date.........: 2026.12.6
 *Section......: 10:00 AM
 *GitHub Repo..: https://github.com/Derek0010/MathTutorV6
 *Description..: All math tutor functions
 */

#include <iostream> //allows for cin cout
#include <cstdlib> //allows to use rand and srand
#include <string> // for the get line
#include <cctype> //for tolower function
#include <limits> //for user entering non numeric values
#include <vector> //allows vector functions
#include <iomanip> //need for setw
#include <fstream>
#include <stdexcept>

using namespace std;

// initialize constant variables
const string FILE_NAME = "MathTutorData.txt";
int const MAX_ATTEMPTS = 3;
int const LEVEL_RANGE_CHANGE = 10; //based on level changing random left and right num

// use to convert a random number to a specific math type
enum MathType {ADD=1, SUBTRACT, MULTIPLY, DIVIDE};

 /******************************************************************
 * Displays the program AASCI art and tells math jokes
 * Params: n/a
 * Return: void
 * *****************************************************************/
 void DisplayProgramIntro() {
     //displaying ascii art using raw text
     cout << R"(
****************************************************************************
 _____ _                  _          _
|_   _(_)_ __ ___   ___  | |_ ___   | | ___  __ _ _ __ _ __    _   _  ___
  | | | | '_ ` _ \ / _ \ | __/ _ \  | |/ _ \/ _` | '__| '_ \  | | | |/ _ \
  | | | | | | | | |  __/ | || (_) | | |  __/ (_| | |  | | | | | |_| | (_) |
 _|_|_|_|_| |_| |_|\___|_ \__\___/  |_|\___|\__,_|_|  |_| |_|  \__, |\___/
 |  \/  | __ _| |_| |__ | |                                     |___/
 | |\/| |/ _` | __| '_ \| |
 | |  | | (_| | |_| | | |_|
 |_|  |_|\__,_|\__|_| |_(_)
*****************************************************************************)" << endl;

     //welcoming the user to the math tutor
     cout << "Hello and welcome to Simple Math Tutor! Its time to learn math." << endl;
     cout << "*****************************************************************************" << endl;
     //displaying math jokes and facts to  user
     cout << "Fun Math Jokes!" << endl;
     cout << "   * Did you know that reality breaks when you try to divide 0 by 0? " << endl;
     cout << "   * What do you call a number that can't sit still? A roamin' numeral! " << endl;
     cout << "   * Turns out 6 and 7 also hate the 67 brainrot meme!" << endl;
     cout << "*****************************************************************************" << endl;
     return;
 } // End of DisplayProgramIntro

 /*********************************************************************
  * Get the use's name and welcomes the user
  * Params: n/a
  * Return: the user's name
  *********************************************************************/
 string GetUserName() {
     string userName;
     //ask and get users name
     cout << "What is your full name? ";

     //getting user's full name
     getline(cin, userName);

     //welcoming user with full name
     cout << "Welcome " << userName << ", are you ready for a simple math game?" << endl;
     cout << endl; //creating space between question and welcoming user

     return userName;
 } // end of GetUserName

/*********************************************************************
 * Displays the users summary report
 * Params: 2D vector of all of the question the user answered
 * Return: void
 *********************************************************************/
vector<int> GenerateRandomQuestion(int &mathLevel) {
    char mathSymbol = '?'; //possible +,-,/,*
    int leftNum = 0;
    int rightNum = 0;
    MathType mathType = ADD; //random enum with num to select mathSymbol between 1-4
    int correctAnswer = 0;
    int temp = 0; // makes sure left is larger than right for sub
    int currentRange = LEVEL_RANGE_CHANGE; //LEVEL_RANGE_CHANGE * mathLevel

    //generate left and right num using random nums 1-currentRange based on users level
    currentRange = LEVEL_RANGE_CHANGE * mathLevel;


    leftNum = rand() % (currentRange) + 1;
    rightNum = rand() % (currentRange) + 1;

    //generate mathType using random 1-4
    mathType = static_cast<MathType>(rand() % 4 + 1);

    //using switch to select operator based on mathType with default
    switch(mathType){
        case ADD:
            correctAnswer = leftNum + rightNum;
            mathSymbol = '+';
            break;

        case SUBTRACT:
            if (leftNum < rightNum) { //added to insure that left is greater than right
                temp = leftNum;
                leftNum = rightNum;
                rightNum = temp;
            }
            correctAnswer = leftNum - rightNum;
            mathSymbol = '-';
            break;

        case MULTIPLY:
            correctAnswer = leftNum * rightNum;
            mathSymbol = '*';
            break;

        case DIVIDE:
            correctAnswer = leftNum; //to eliminate fractions
            leftNum *= rightNum;
            mathSymbol = '/';
            break;

        default:
            cout << "Invalid question type: " << mathType << endl;
            cout << "Please report this error to Derek and Bryce!" << endl;
            throw runtime_error("Invalid math type");
    } //end of switch

    // vector to store each part of the math question as an int
    return{mathLevel, leftNum, mathSymbol, rightNum, correctAnswer};
} // end of GenerateRandomQuestion


 /*********************************************************************
  * Keep looping until the user enters a valid numeric value
  * Params: n/a
  * Return: the user's numeric input
  *********************************************************************/
 int GetNumericValue() {
     int userAnswer = 0;
     // Loop until the user enters numeric data
     while (!(cin >> userAnswer)) {
         cin.clear(); // clear the cin error flag
         cin.ignore(numeric_limits<streamsize>::max(),
                    '\n'); // ignore the max input, up to '\n'
         cout << "\tInvalid input!" << endl;
         cout << "\tPlease enter a number: ";
     } // end of get userAnswer while loop

     return userAnswer;
 } // end of GetNumericValue

/*********************************************************************
 * Give the user 3 attempts to answer the questions correctly
 * Params: userName to address the user, and current question data as a vector
 * Return: true if they answered it correctly, otherwise false
 *********************************************************************/
bool GiveThreeAttempts(string userName, vector<int> &currentQuestion) {
    int userAnswer = 0;
    bool isCorrect = false;

    // pull the question's data out of the vector
    int mathLevel = currentQuestion.at(0);
    int leftNum = currentQuestion.at(1);
    char mathSymbol = static_cast<char>(currentQuestion.at(2));
    int rightNum = currentQuestion.at(3);
    int correctAnswer = currentQuestion.at(4);

    // start of for loop to output allQuestions based on MAX_ATTEMPTS
    for (int i = 1; i <= MAX_ATTEMPTS; i++) {
        cout << "[Level #" << mathLevel << "] " << userName << ", what does "
            << leftNum << mathSymbol << rightNum << " = ";

        userAnswer = GetNumericValue();

        if (userAnswer == correctAnswer) {
            isCorrect = true;
            cout << "\tCorrect answer!" << endl;
            currentQuestion.push_back(i); // adds the # of attempts to the currentQuestion vector
            break;
        }
        else { // If user is out of attempts
            if (i >= MAX_ATTEMPTS) {
                cout << "\tYou are out of attempts" << endl;
                cout << "\tThe correct answer is : " << correctAnswer << endl;
                currentQuestion.push_back(0);
                continue;
            }
            else { // tells user how many attempts remain
                cout << "\tThat is incorrect" << endl;
                cout << "\tYou have " << MAX_ATTEMPTS - i << " remaining." << endl;
                continue;
            }//end of inner if-else
        }//end of outer if else for correctAnswer
    } // end of for loop

    return isCorrect;
} // end of GiveThreeAttempts

/*********************************************************************
 * Changes level based on if they get 3 wrong or right
 * Params: totalCorrect, totalIncorrect, and mathLevel
 * Return:
 *********************************************************************/
void CheckForLevelChange(int &totalCorrect, int &totalIncorrect, int &mathLevel) {

    // leveling up or down if totalCorrect or totalIncorrect is 3
    if (totalCorrect == 3) {
        mathLevel++;
        //reset correct and incorrect so logic works all the time
        totalCorrect = 0;
        totalIncorrect = 0;

        cout << "\tCongrats you leveled up to level " << mathLevel << "!" << endl;
        cout << "\tYour number range has increased to 1 - " << (mathLevel * LEVEL_RANGE_CHANGE) << endl;
    }
    else if (totalIncorrect == 3 && mathLevel > 1) {
        mathLevel--;
        //reset correct and incorrect so logic works all the time
        totalCorrect = 0;
        totalIncorrect = 0;


        cout << "\tBummer you leveled down to " << mathLevel  << endl;
        cout << "\tYour number range has decreased to 1 - " << (mathLevel * LEVEL_RANGE_CHANGE) << endl;
    }//end of leveling up or down if else
}

/*********************************************************************
 * Asks the user if they want to play again and keeps asking until a valid input is entered
 * Params: the users name
 * Return: the user's Y or N input
 *********************************************************************/
string AskYesOrNoQuestion(string question) {
     string userInput = "?";

    getline(cin, userInput); //clears the input buffer

     // loop to ask user for another question and gives error if input isn't yes=y/no=n
     while (true) {
         cout << question << " (Y/N)" << endl;
         cin >> userInput;

         //loop to ignore case
         for (int i = 0; i < userInput.size(); i++) {
             userInput.at(i) = tolower(userInput.at(i));
         } //end of loop for lowercase input

         if (userInput == "yes" || userInput == "y" || userInput == "no" || userInput == "n") {
             break;
         } else {
             cout << "Invalid input!" << endl;
         }
     } // end of while true

     return userInput;
 } // end of AskToPlayAgain

/*********************************************************************
 * Displays the users summary report
 * Params: 2D vector of all of the question the user answered
 * Return: void
 *********************************************************************/
void DisplaySummaryReport(const vector<vector<int>> &allQuestions) {

    int mathLevel = 1;
    int leftNum = 0;
    char mathSymbol = '?'; //possible +,-,/,*
    int rightNum = 0;
    int correctAnswer = 0;
    int attempts = 0; // variable to get # of attempts from 2D vector
    int totalCorrect = 0;
    int totalIncorrect = 0;


    // display report heading
    cout << setfill('=') << setw(35) << "" << endl;
    cout << setfill(' ');
    cout << setw(10) << left << " " << "Summary Report" << endl;
    cout << setfill('=') << setw(35) << "" << endl;
    cout << setfill(' ');
    cout << setw(6) << left << "Level" << setw(5) << " ";
    cout << setw(14) << left << "Question" << setw(9) << left << "Attempts" << endl;
    cout << "----- ------------------ ---------" << endl;

    // loop through the 2D vector to display all allQuestions
    for (int i = 0; i < allQuestions.size(); i++) {
        // pull the current currentQuestion's data out into more readable variables
        mathLevel = allQuestions.at(i).at(0);
        leftNum = allQuestions.at(i).at(1);
        mathSymbol = static_cast<char>(allQuestions.at(i).at(2));
        rightNum = allQuestions.at(i).at(3);
        correctAnswer = allQuestions.at(i).at(4);
        attempts = allQuestions.at(i).at(5);

        // display the question
        cout << " " << setw(2) << right << mathLevel << " "
             << setw(5) << right << leftNum << " " << mathSymbol
             << " " << setw(5) << left << rightNum << "="
             << setw(5) << right << correctAnswer;

        if (attempts != 0) {
            // display number of attempts
            cout << setw(7) << " " << attempts << endl;
            totalCorrect++;
        } else {
            // display incorrect
            cout << setw(12) << "Incorrect" << endl;
            totalIncorrect++;
        }
    } // end of for loop

    cout << endl;
    // display summary totals
    cout << setfill('=') << setw(35) << "" << endl;
    cout << right << setfill(' ');
    cout << "Total Questions: " << setw(3) << allQuestions.size() << endl;
    cout << "Total Correct:   " << setw(3) << totalCorrect << endl;
    cout << "Total Incorrect: " << setw(3) << totalIncorrect << endl;
    cout << "Average Correct: " << setw(3) << (totalCorrect * 100) / allQuestions.size() << "%" << endl;
    cout << setfill('=') << setw(35) << "" << endl;
    return;
} // End of DisplaySummaryReport

/*********************************************************************
 * Asks the user if they'd like to save their game, and if so saves it to a file
 * Params: userName, vector<vector<int>>, allQuestions
 * Return: void
 *********************************************************************/
void SaveCurrentGame(string userName, const vector<vector<int>> & allQuestions) {
     string userInput = "?";
     userInput = AskYesOrNoQuestion(userName + ", do you want to save your game?: ");
     if (userInput == "y" || userInput == "Y"){
         ofstream outFS;
         outFS.open(FILE_NAME);
         if (!outFS.is_open()) {
             throw runtime_error("Could not open file " + FILE_NAME);
         }

         for (int i = 0; i < allQuestions.size(); i++) {
             outFS << allQuestions.at(i).at(0) << " "
             << allQuestions.at(i).at(1) << " "
             << allQuestions.at(i).at(2)
             << " " << allQuestions.at(i).at(3) << " "
             << allQuestions.at(i).at(4) << " "
             << allQuestions.at(i).at(5) << endl;
         }
         outFS.close();
         cout << allQuestions.size() << " questions saved to " << FILE_NAME << endl;
         cout << "Game successfully saved" << endl;
         return;
     }//end of if userInput
     cout << "Save game cancelled" << endl;
     return;
 }//end of SaveCurrentGame

/*********************************************************************
 * Asks user if they'd like to load their previous game, and if so then loads it
 * Params: userName, vector<vector<int>>, allQuestions
 * Return: mathLevel
 *********************************************************************/
int LoadPreviousGame(string userName, vector<vector<int>> & allQuestions) {
     string userInput = "?";
     ifstream inFS;

     int mathLevel = 1;
     int leftNum = 0;
     int mathSymbol = 0;
     int rightNum = 0;
     int correctAnswer = 0;
     int attempts = 0; // variable to get # of attempts from 2D vector

     int loaded_questions = 0;

     inFS.open(FILE_NAME);

     if (!inFS.is_open()) {
         cout << " Looks like you have never played the game before, good luck! "<< endl;
         return 1;
     }//end of if statement

     userInput = AskYesOrNoQuestion(userName + ", do you want to load your previous game?");
     if (userInput == "n" or userInput == "N") {
         cout << " Cancelled Loading" << endl;
         return 1;
     }//end of if statement
    cout << "Loading game, please wait. " << endl;

     while (inFS >> mathLevel >> leftNum >> mathSymbol >> rightNum >> correctAnswer >> attempts) {
         allQuestions.push_back({ mathLevel, leftNum, mathSymbol, rightNum, correctAnswer, attempts});
         loaded_questions++;

     }//end of while loop

     if (!inFS.eof()) {
         throw runtime_error("Bad data in file " + FILE_NAME);
     }
     inFS.close();
     cout << loaded_questions << " questions loaded from " << FILE_NAME << endl;
     return mathLevel;
 }//end of LoadPreviousGame

