// boggle.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <fstream>
#include <random>
#define NOMINMAX //stops windows.h from breaking min and max
#include <Windows.h>
#include <thread>
#include <chrono>
#include "asciiArt.h"


using namespace std;


/*
Pre: cout is valid, positive number entered
Post: A specified number of newlines are output to the console
*/
void newLines(int numberOfNewLines) {
    while (numberOfNewLines > 0) {
        cout << endl;
        numberOfNewLines--;
    }
}

/*
Pre: a string is taken in
Post: The uppercase verion of the string is returned
*/
string upperCaseString(string word) {
    for (int i = 0; i < word.length(); i++) {//loops through string and makes it uppercase
        word[i] = toupper(word[i]);
    }
    return word;
}


/*
Pre: Takes ina string
Post: returns true only if the word only contains alphabet charecters
*/
bool alphabetChecker(string word) {
    bool onlyAlphabet = true;
    for (int i = 0; i < word.length(); i++) {//loops through string and checks it
        if (word[i] < 65 || word[i] > 90) {
            onlyAlphabet = false;
        }
    }
    return onlyAlphabet;
}


/*
Pre: TH eoptions file exists
Post: The options file is written to in the correct manner. 
It should only be written to using this function to avoid the possibility of being written to in a differnt format.
*/
void optionsFileWritter(int lifetimePoints, int lifetimeSeconds, int highscore, double bestPointsPerSec, bool colour) {
    //create the file if it does not exist, completely overwrite it if it does
    ofstream options("options.txt");
    options << lifetimePoints << endl;
    options << lifetimeSeconds << endl;
    options << highscore << endl;
    options << bestPointsPerSec << endl;
    options << colour << endl;


    //close the save file
    options.close();


}

/*
Pre: cout must be valid, the array must be 5 by 5
Post: Th array is nicely displayed to the console
*/
void boardDisplayer(char arr[5][5]) {
    cout << ".-----------."<<endl;
    for (int i = 0; i < 5; i++) {
        cout << "| ";
        for (int j = 0; j < 5; j++) {
            cout << arr[i][j] << " ";
        }
        cout << "|\n";
    }
    cout << "'-----------'"<<endl;
}



/*
@param question is the question that the user must answer
Pre: Valid place for the function to return to
Post: A string is returned
*/
string stringIn(string question) {
    //ask the user thequestion
    std::cout << question;

    string garbage;

    while (!(getline(cin, garbage))) {//contiues until cin can be put into garbage. cin >> garbage evaluates to false if it cannot be performed
        //error message
        //not sure how the user can type in something to cin that is not a string, but if they somehow do, I have and error message to catch them.
        std::cout << "\nInvalid input. Not a string. I have no clue how you manged to enter something that is not a string, so congratualtions, you broke this more than I ever could have expected!\nYou win!\n";

        //clear the error in cin
        cin.clear();

        //remove all charecters in cin
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        //ask the question again
        std::cout << question;

    }

    //returns the garbage
    return garbage;


}



/*
@param question is the question that the user must answer
@param minValue is the minimum acceptable length of string that the user can enter (inclusive)
@param maxValue is the maximum acceptable length of string that the user can enter (inclusive)
Pre: Valid place for the function to return to
Post: An string in the range(inclusive) is returned
*/
string stringMM(string question, size_t minValue, size_t maxValue) {


    string garbage = stringIn(question);//uses my previously made stringIn function, then checks if it meets the value restrictions

    while (garbage.length() < minValue || garbage.length() > maxValue) {//continues while garbage is smaller then the minumum or greater then the maximum
        //error message
        std::cout << "\nInvalid range. Data is not within valid length.\n";


        //clear cin (there wont be an error, but it can't hurt to clear cin)
        cin.clear();

        //remove all charecters in cin
        //cin.ignore(numeric_limits<streamsize>::max(), '\n'); not needed as getline already removes what it extracts from cin


        //gives the user another chance to enter data in the range
        garbage = stringIn(question);


    }

    //returns the garbage
    return garbage;

}



/*

@param question is the question that the user must answer
Pre: Valid place for the function to return to
Post: A true is returned for a yes and a false is returned for a no
*/
bool yOrN(string question) {


    //gets user input
    char garbage = (stringIn(question))[0];

    while (!(garbage == 'y' || garbage == 'Y' || garbage == 'n' || garbage == 'N')) {//continues to ask until the char is y Y n or N
        //error message
        std::cout << "\nInvalid input. Not an y or n.\n";


        //ask the question again
        garbage = (stringIn(question))[0];


    }

    //if it is a no, return false
    if (garbage == 'n' || garbage == 'N') {
        return false;
    }

    //otherwise return true
    return true;





    return true;
}

/*
Pre: quation to ask
Post: An integer is returned no matter how many times it takes the user to enter one
*/
int intIn(string prompt) {
    //ask the prompt
    cout << prompt;

    int garbage;//garbage value to hold the int

    bool failed = true;//assume th euser has messed it up somehow

    string line;//line to grab th ecurrent line from cin

    while (failed) {

        getline(cin, line);//gets line from cin

        try {//try catch loop to deal with invalid input
            garbage = stoi(line);//converts the strin gto an integer

            failed = false;//set failed to false to get out of loop

        }
        catch (...) {
            cout << "Unable to convert string to int." << endl;

            //ask the question again
            cout << prompt;

        }
    }

    return garbage;
}






/*
Pre: The file to print must be valid, the error files must be valid
Post: An interger within the lower and upper bouds inclusive is returned
*/
int intMM(string prompt, int minValue, int maxValue) {
    int garbage = intIn(prompt);//gets input using previously made int in function


    while (garbage < minValue || garbage > maxValue) {
        

        //asks the user again usisng intIn
        garbage = intIn(prompt);
    }

    return garbage;
}



/*
Pre: takes in a boggle board, row, column, index, and word, then recursively searches to see if the word can be made at that position
*/
bool recSearch(char arr[5][5], int row, int col, int index, string word) {
    //base cases
    if (row < 0 || row > 5 || col < 0 || col > 5) {//if the row and col is out of bouds return false
        return false;
    }
    if (arr[row][col] != word[index]) {//if teh letter does not match return false
        return false;
    }
    if (index == word.length() -1) {//if the letters match, and we are on the last letter of the word, return true
        return true;
    }
    //otherwise, if the letters match, but we are not at the end of teh word, recursively search the surrounding 8 tiles
    
    if (arr[row][col] == word[index]) {
        //set up var that will be true if any of teh 8 surrounding tiles are true
        bool success = false;

        //note teh curretn leter and replace it with a placeholder the user cannot enter
        char currentLetter = arr[row][col];
        arr[row][col] = '-';

        //8 surrounding tiles test
        for (int i = -1; i < 2; i++) {
            for (int j = -1; j < 2; j++) {
                if (recSearch(arr, row +i, col+j, index + 1, word)) {
                    success = true;
                }
            }
        }


        //put the actual letter back in the array so nothing is destroyed
        arr[row][col] = currentLetter;

        //if there was sucess on any of the 8 surrounding tiles, return true
        if (success == true) {
            return true;
        }
        else {//if there is not sucess in the 8 surrounding tiles, then this branch has failed
            return false;
        }
    }
    
    return false;//should non of these cases return a value (somehow, though i dont know how) return false
    
    



    
}


/*
Pre: random must be working
Post: Return a char with the distribution of the game of boggle
*/
char boggleDist() {
    // random number generators
    random_device rd;   // non-deterministic generator
    mt19937 gen(rd());  // to seed mersenne twister.
    uniform_int_distribution<> dist(0, 149); // distribute results between 65 and 95 inclusive, which is the range of uppercase ascii
    
    //make random number
    int num = dist(gen);
    //output charecters at the correct frequencies
    if (num < 19) {
        return 'E';
    }if (num < 32) {
        return 'T';
    }if (num < 44) {
        return 'A';
    }if (num < 56) {
        return 'R';
    }if (num < 67) {
        return 'I';
    }if (num < 78) {
        return 'N';
    }if (num < 89) {
        return 'O';
    }if (num < 98) {
        return 'S';
    }if (num < 19) {
        return 'E';
    }if (num < 104) {
        return 'D';
    }if (num < 109) {
        return 'C';
    }if (num < 114) {
        return 'H';
    }if (num < 119) {
        return 'L';
    }if (num < 123) {
        return 'F';
    }if (num < 127) {
        return 'M';
    }if (num < 131) {
        return 'P';
    }if (num < 135) {
        return 'U';
    }if (num < 138) {
        return 'G';
    }if (num < 141) {
        return 'Y';
    }if (num < 143) {
        return 'W';
    }if (num < 144) {
        return 'B';
    }if (num < 145) {
        return 'J';
    }if (num < 146) {
        return 'K';
    }if (num < 147) {
        return 'Q';
    }if (num < 148) {
        return 'V';
    }if (num < 149) {
        return 'X';
    }if (num < 150) {
        return 'Z';
    }


}



/*
Pre: cout must be valid, the options file must be valid
Post: The user has a lovely game of boggle, then decides if they want to play again
*/
bool gameLoop() {


    //read in all of the saved options
    ifstream options("options.txt");
    int lifetimePoints;
    int lifetimeSeconds;
    int highscore;
    double bestPointsPerSec;
    bool colour;

    options >> lifetimePoints;
    options >> lifetimeSeconds;
    options >> highscore;
    options >> bestPointsPerSec;
    options >> colour;

    options.close();

    //colour varibles so its easy to set the colour of text
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);;//gets the handle of the current windows console
    int black = 0;
    int blue = 1;
    int green = 2;
    int aqua = 3;
    int red = 4;
    int purple = 5;
    int yellow = 6;
    int white = 7;
    int grey = 8;
    int lightBlue = 9;
    int lightGreen = 10;
    int lightAqua = 11;
    int lightRed = 12;
    int lightPurple = 13;
    int lightYellow = 14;
    int brightWhite = 15;


    //varibles
    char boggleBoard[5][5];
    int secondsInRound;
    int points = 0;
    chrono::system_clock::time_point startTime;
    bool readyToPlay = false;
    string userWord;
    bool onlyAlphabet;
    bool wordExists;
    double pointsPerSecond=0;
    bool dictonaryHasWords = false;
    vector<string> wordList;
    string line;
    vector<string> userEnteredWords;


    //load the dictonary file into the word list so we can check for valid words
    ifstream dictFile("word-list.txt");

    if (dictFile.good()) {//only works if the input stream is valid
        dictonaryHasWords = true;
        while (getline(dictFile, line)) {
            wordList.push_back(upperCaseString(line));
        }
    }
    dictFile.close();


    //
    //fill in the board with uppercase ascii charecters
    // 
    
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            boggleBoard[i][j] = boggleDist();
        }
    }
    
    //ask the user how long of a match they would like
    secondsInRound = intMM("How long of a round (in seconds) would you like for this round of boggle? (max ten mins): ", 1, 600);



    //ask the user if they are ready to play
    while (!readyToPlay) {
        newLines(10);
        cout << "The board has been created!" << endl;
        readyToPlay = yOrN("Are you ready for the game of your life? (y/n): ");
    }



    startTime = chrono::system_clock::now();//grabs the curretn time

    //contiues until the different between start and end time is greater than the seconds in the round
    while (chrono::duration_cast<chrono::seconds>(chrono::system_clock::now() - startTime) <= chrono::seconds( secondsInRound)) {//continues until you run out of time
        //calculate if there is a new highscore or best points
        if (points > highscore) {
            highscore = points;
        }
        pointsPerSecond = ((double)points) / ((double)secondsInRound);
        if (pointsPerSecond > bestPointsPerSec) {
            bestPointsPerSec = pointsPerSecond;
        }
        
        
        //large gap
        newLines(20);

        if (colour) {
            cout << "Highscore: ";
            SetConsoleTextAttribute(hConsole, blue);
            cout<< highscore << endl;
            SetConsoleTextAttribute(hConsole, white);
            cout << "Best points per second ";
            SetConsoleTextAttribute(hConsole, purple);
            cout << bestPointsPerSec << endl;
            SetConsoleTextAttribute(hConsole, white);
        }
        else {
            cout << "Highscore: " << highscore << endl;
            cout << "Best points per second " << bestPointsPerSec << endl;
        }
        
        //display the board
        boardDisplayer(boggleBoard);
        //display other relevant info
        if (colour) {
            cout << "Points: ";
            SetConsoleTextAttribute(hConsole, lightBlue);
            cout<< points << endl;
            SetConsoleTextAttribute(hConsole, white);
            cout << "Points per second: ";
            SetConsoleTextAttribute(hConsole, lightPurple);
            cout<< pointsPerSecond << endl;
            SetConsoleTextAttribute(hConsole, white);
            cout << "Time remaining: ";
            //change the colour of the time depending on how much time is left
            if (chrono::seconds(secondsInRound) - chrono::duration_cast<chrono::seconds>(chrono::system_clock::now() - startTime) < chrono::seconds(10)) {
                SetConsoleTextAttribute(hConsole, lightRed);
            }
            else if (chrono::seconds(secondsInRound) - chrono::duration_cast<chrono::seconds>(chrono::system_clock::now() - startTime) < chrono::seconds(30)) {
                SetConsoleTextAttribute(hConsole, lightYellow);
            }
            else {
                SetConsoleTextAttribute(hConsole, lightGreen);
            }
            cout << chrono::seconds(secondsInRound) - chrono::duration_cast<chrono::seconds>(chrono::system_clock::now() - startTime) << endl;
            SetConsoleTextAttribute(hConsole, white);
        }
        else {
            cout << "Points: " << points << endl;
            cout << "Points per second: " << pointsPerSecond << endl;
            cout << "Time remaining: " << chrono::seconds(secondsInRound) - chrono::duration_cast<chrono::seconds>(chrono::system_clock::now() - startTime) << endl;
        }
        
        //display time left


        //ask user to enter a word
        userWord = stringMM("PLease enter your found word: ", 3, 64);//boggle words must be three charecters long, and it is impossible for them to be more than 64 carecters long

        //uppercase it
        userWord = upperCaseString(userWord);

        //check for non-alphabet charecters
        onlyAlphabet = alphabetChecker(userWord);

        //reset word exists - it will be false if the word contains non alphabet carecters, or if it is not found in the boggle board
        wordExists = false;

        //check if the user has already enterd the word
        if (find(userEnteredWords.begin(), userEnteredWords.end(), userWord) == userEnteredWords.end()) {//evaluateds to true if the word is not already entered
            //if it only contais alphabet carecters, check if the word exist in the board
            
            if (onlyAlphabet) {
                for (int i = 0; i < 5; i++) {//loops through whole boggle board and runs rec search on every place
                    for (int j = 0; j < 5; j++) {
                        if (recSearch(boggleBoard, i, j, 0, userWord)) {
                            wordExists = true;
                            
                        }
                        
                    }

                }

                if (wordExists) {//this si the most computationally difficult task, so it is done at the end
                    //check if the word is in the loaded dictonary
                    if (find(wordList.begin(), wordList.end(), userWord) == wordList.end()) {//true if the word is not in the wordlist
                        wordExists = false;
                    }
                }
                

            }
        }

        
        userEnteredWords.push_back(userWord);
       


        if (wordExists) {//output vicotry message
            cout << "That is a valid word!\nYou get " << (userWord.length() - 2) << " points!" << endl;
            points = points + userWord.length() - 2;
        }
        else {
            cout << "That is an invalid word. \nYou get no points" << endl;
        }


    }
    //after the game
    
    newLines(20);
    //congratulatory messages

    if (colour) {
        cout << "Congratulations!\nYou manged to get ";
        SetConsoleTextAttribute(hConsole, lightBlue);
        cout << points;
        SetConsoleTextAttribute(hConsole, white);
        cout << " points in just ";
        SetConsoleTextAttribute(hConsole, lightGreen);
        cout << secondsInRound;
        SetConsoleTextAttribute(hConsole, white);
        cout << " seconds!\nYou got ";
        SetConsoleTextAttribute(hConsole, lightPurple);
        cout << pointsPerSecond;
        SetConsoleTextAttribute(hConsole, white);
        cout << " points per second."<<endl;
        if (points == highscore) {

            cout << "\nCongratulations! You got a new high score of ";
            SetConsoleTextAttribute(hConsole, blue);
            cout << highscore;
            SetConsoleTextAttribute(hConsole, white);
            cout << "." << endl;
        }
        if (pointsPerSecond == bestPointsPerSec) {
            cout << "\nCongratulations! You have a new best points per second of ";
            SetConsoleTextAttribute(hConsole, purple);
            cout << bestPointsPerSec;
            SetConsoleTextAttribute(hConsole, white);
            cout<< "." << endl;
        }
    }
    else {
        cout << "Congratulations!\nYou manged to get " << points << " points in just " << secondsInRound << " seconds!\nYou got " << pointsPerSecond << " points per second."<<endl;
        if (points == highscore) {

            cout << "\nCongratulations! You got a new high score of " << highscore << "." << endl;
        }
        if (pointsPerSecond == bestPointsPerSec) {
            cout << "\nCongratulations! You have a new best points per second of " << bestPointsPerSec << "." << endl;
        }
    }


    optionsFileWritter(lifetimePoints + points, lifetimeSeconds + secondsInRound, highscore, bestPointsPerSec, colour);


    return !yOrN("Would you like to quit the game? (y/n): ");

   
}






/*
Pre: cout must be valid
Post: The user is given a (bad) explaination of how to play boggle until they understand

*/
void explaination() {
    bool userUnderstands = false;
    while (!userUnderstands) {
        cout << "How to play boggle: Git good.\n\n";
        userUnderstands = yOrN("Do you understand? (y/n): ");
    }
    
}




/*
Pre: cout and options.txt must be valid
Post: The options in options.txt are adjusted how the user wants them to be adjusted
*/
void options() {

    //read in all of the saved options
    ifstream options("options.txt");
    int lifetimePoints;
    int lifetimeSeconds;
    int highscore;
    double bestPointsPerSec;
    bool colour;

    options >> lifetimePoints;
    options >> lifetimeSeconds;
    options >> highscore;
    options >> bestPointsPerSec;
    options >> colour;
    
    options.close();

    cout << "Your lifetime points are: " << lifetimePoints << endl;
    cout << "Your lifetime seconds are: " << lifetimeSeconds << endl;
    cout << "Your highscore is: " << highscore << endl;
    cout << "Your best points per second is: " << bestPointsPerSec << endl;
    cout << "Your colour is set to: " << colour << endl;
    colour = yOrN("Would you like to enable colour? (y/n): ");

    optionsFileWritter(lifetimePoints, lifetimeSeconds, highscore, bestPointsPerSec, colour);







}


/*
Pre: the options file may or may not exist
Post: the file exists and it is organised in a valid way
*/
void fileChecker() {
    ifstream options("options.txt");//tries to open the options file


    if (options.good()) {//if it exists, we're fine and we continue
        cout << "Options have been found." << endl;
    }
    else {//otherwise we make the file, give it default values then continue
        cout << "No options have been found. \nCreating default options." << endl;
        ofstream optionsMaker("options.txt");

        optionsMaker.close();

        optionsFileWritter(0, 0, 0, 0, 1);
    }

    options.close();//always remeber to close the file

    

}

int main()
{
    fileChecker();//check if file exist, and if not, it makes it exist
    bool keepGoing = true;//by default we keep going

    while (keepGoing) {

        //title screen
        asciiArt myArt;

        myArt.titleScreen();

        

        cout << "Welcome to boggle!\nA delightful experience of fun pleasure awaits you.\n\nGet ready to sacrifice your name in pursuit of the ultimate boggle experience!"<<endl;
        //user choice
        int userChoice = intMM("Enter a 1 to hear an explaination of how to play boggle\nEnter a 2 to change options\nEnter a 3 to play a new game of boggle.\n", 1, 3);


        //does what the user chooses to do
        if (userChoice == 1) {
            explaination();
        }
        if (userChoice == 2) {
            options();
        }
        if (userChoice == 3) {
            keepGoing = gameLoop();//if the user wishes to quit after a round of boggle they can
        }
    }



    //thank you message

    cout << "\nThank you for playing!\n";
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
