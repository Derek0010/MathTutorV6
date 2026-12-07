/*
*Program......: MathTutorV6
 *Programmer(s)..: Bryce Keller and Derek Nelson
 *Date.........: 2026.12.6
 *Section......: 10:00 AM
 *GitHub Repo..: https://github.com/Derek0010/MathTutorV6
 *Description..: header file with all function prototypes
 */

#ifndef MATHTUTORV5_MATH_TUTOR_H
#define MATHTUTORV5_MATH_TUTOR_H
#include <string>
#include <vector>

using namespace std;

void DisplayProgramIntro();
string GetUserName();
vector<int> GenerateRandomQuestion(int &mathLevel);
int GetNumericValue();
bool GiveThreeAttempts(string userName, vector<int> &currentQuestion);
void CheckForLevelChange(int &totalCorrect, int &totalIncorrect, int &mathLevel);
string AskYesOrNoQuestion(string question);
void DisplaySummaryReport(const vector<vector<int>> &allQuestions);
void SaveCurrentGame(string userName, const vector<vector<int>> & allQuestions);
int LoadPreviousGame(string userName, vector<vector<int>> & allQuestions);
#endif //MATHTUTORV5_MATH_TUTOR_H
