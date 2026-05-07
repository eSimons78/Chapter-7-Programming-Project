#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

const int NUM_QUESTIONS = 20;
const double PASSING_SCORE = 70.0;

// Function prototypes
bool getAnswers(string filename, char answers[]);
int gradeExam(char answerKey[], char studentAnswers[], int missedQuestions[]);
void writeReport(char answerKey[], char studentAnswers[], int missedQuestions[], int incorrectCount);

int main()
{
    char correctAnswers[NUM_QUESTIONS];
    char studentAnswers[NUM_QUESTIONS];
    int missedQuestions[NUM_QUESTIONS];

    if (!getAnswers("CorrectAnswers.txt", correctAnswers))
    {
        cout << "Error: Could not open CorrectAnswers.txt" << endl;
        return 1;
    }

    if (!getAnswers("StudentAnswers.txt", studentAnswers))
    {
        cout << "Error: Could not open StudentAnswers.txt" << endl;
        return 1;
    }

    int incorrectCount = gradeExam(correctAnswers, studentAnswers, missedQuestions);

    writeReport(correctAnswers, studentAnswers, missedQuestions, incorrectCount);

    return 0;
}

bool getAnswers(string filename, char answers[])
{
    ifstream inputFile(filename);

    if (!inputFile)
    {
        return false;
    }

    for (int i = 0; i < NUM_QUESTIONS; i++)
    {
        inputFile >> answers[i];
    }

    inputFile.close();
    return true;
}

int gradeExam(char answerKey[], char studentAnswers[], int missedQuestions[])
{
    int incorrectCount = 0;

    for (int i = 0; i < NUM_QUESTIONS; i++)
    {
        if (answerKey[i] != studentAnswers[i])
        {
            missedQuestions[incorrectCount] = i;
            incorrectCount++;
        }
    }

    return incorrectCount;
}

void writeReport(char answerKey[], char studentAnswers[], int missedQuestions[], int incorrectCount)
{
    int correctCount = NUM_QUESTIONS - incorrectCount;
    double percentage = (static_cast<double>(correctCount) / NUM_QUESTIONS) * 100;

    cout << fixed << setprecision(2);

    cout << "Exam Grader Report" << endl;
    cout << "------------------" << endl;

    if (incorrectCount == 0)
    {
        cout << "No questions were missed." << endl;
    }
    else
    {
        cout << "Missed Questions:" << endl;
        cout << left << setw(12) << "Question"
             << setw(18) << "Correct Answer"
             << setw(18) << "Student Answer" << endl;

        for (int i = 0; i < incorrectCount; i++)
        {
            int questionIndex = missedQuestions[i];

            cout << left << setw(12) << questionIndex + 1
                 << setw(18) << answerKey[questionIndex]
                 << setw(18) << studentAnswers[questionIndex] << endl;
        }
    }

    cout << endl;
    cout << "Total Incorrect: " << incorrectCount << endl;
    cout << "Score: " << percentage << "%" << endl;

    if (percentage >= PASSING_SCORE)
    {
        cout << "Result: Pass" << endl;
    }
    else
    {
        cout << "Result: Fail" << endl;
    }
}