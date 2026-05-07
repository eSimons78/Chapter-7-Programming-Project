#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

// Function prototypes
void getTeams(string filename, vector<string>& teams);
void displayTeams(const vector<string>& teams);
int findWinner(string teamName, const vector<string>& winners);

int main()
{
    vector<string> teams;
    vector<string> winners;
    string teamName;

    getTeams("Teams.txt", teams);
    getTeams("WorldSeriesWinners.txt", winners);

    cout << "World Series Champions Program" << endl;
    cout << "--------------------------------" << endl;

    displayTeams(teams);

    cout << endl;
    cout << "Enter the name of a team to see how many times they won the World Series." << endl;
    cout << "Enter quit to end the program." << endl;
    cout << endl;

    cout << "Team name: ";
    getline(cin, teamName);

    while (teamName != "quit")
    {
        int wins = findWinner(teamName, winners);

        cout << endl;
        cout << teamName << " won the World Series " << wins << " time(s) from 1903 to 2012." << endl;
        cout << endl;

        cout << "Enter another team name or quit to end the program: ";
        getline(cin, teamName);
    }

    cout << endl;
    cout << "Program ended." << endl;

    return 0;
}

// Reads team names from a file and stores them in a vector
void getTeams(string filename, vector<string>& teams)
{
    ifstream inputFile;
    string teamName;

    inputFile.open(filename);

    if (!inputFile)
    {
        cout << "Error: Could not open " << filename << endl;
        exit(1);
    }

    while (getline(inputFile, teamName))
    {
        teams.push_back(teamName);
    }

    inputFile.close();
}

// Displays all teams from the teams vector
void displayTeams(const vector<string>& teams)
{
    cout << "Teams that have won the World Series:" << endl;
    cout << "-------------------------------------" << endl;

    for (string team : teams)
    {
        cout << team << endl;
    }
}

// Counts how many times the selected team appears in the winners vector
int findWinner(string teamName, const vector<string>& winners)
{
    int count = 0;

    for (string winner : winners)
    {
        if (winner == teamName)
        {
            count++;
        }
    }

    return count;
}