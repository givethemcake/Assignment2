#pragma once
//#include "Player.h"
//#include "PlayerCard"
#include<fstream>
#include<iostream>

using namespace std;

struct Player {
	char name[50];
	int age;
	char role[20];
	float battingAvg;
	float bowlingAvg;
	float economy;
	float recentForm; // 0-10.0
	int fitnessLevel; //0-100
	float experienceScore;
	int matchesPlayed;
	float influenceScore; // 0-10.0
	float pressureIndex; // 0-10.0
	int fatigueLevel; //0-100
	float adaptabilityRating; // 0-10.0
	float partnershipScore; // 0-10.0
	bool selected;
	int ArrIndex;
	static int collectiveFatigue;
	static int totalPlayersSelected; // exact 15
	static int batsmanSelected; // min 5
	static int bowlersSelected; //min 3
	static int AllrounderSelected;
	static int pressureIndexCount;
	static int CollectiveInfluenceScore;
	static int influenceFloor;
	//use default constructor set everything to null

	Player();

	static int loadSquad(Player*& squad, const char* filename);
	bool SelectpLayer() { if (selected) return false;  selected = true;  return true; }
	bool deSelectpLayer() { if (!selected) return false;  selected = false;  return true; }
	void DisplayPlayerInfo()const;

};


class PlayerCard {
private:
	Player player;
	float compositeScore;
	float computeComposite() const;
public:
	PlayerCard(Player player);
	PlayerCard operator+(const PlayerCard& other) const;
	PlayerCard operator-(const PlayerCard& other) const;
	PlayerCard operator*(const PlayerCard& other) const;
	PlayerCard operator/(const PlayerCard& other) const;
	bool operator>(const PlayerCard& other) const;
	bool operator<(const PlayerCard& other) const;
	bool operator==(const PlayerCard& other) const;
	void display() const;
	float getComposite() const;
	Player getPlayer() const;
};

void WorldCup(Player*& squad, const char* filename);
bool validateSquad(Player* squad, int count);
float computeWinProbability(float strengthA, float strengthB, float conditionFactor);
void Playing11InterFace();

int loadSquad(Player*& squad, const char* filename)
{
    return Player::loadSquad(squad, filename);
}

int Player::collectiveFatigue = 0;
int Player::totalPlayersSelected = 0;
int Player::batsmanSelected = 0;
int Player::bowlersSelected = 0;
int Player::AllrounderSelected = 0;
int Player::pressureIndexCount = 0;
int Player::CollectiveInfluenceScore = 0;
int Player::influenceFloor = 0;

bool ValidateSquad(int influenceFloor);

int countLine(fstream& File)
{
	char ch = '\0';


	int lines = 1;
	while (File.get(ch))
	{
		if (ch == '\n') lines++;
	}

	File.clear();
	File.seekg(0, ios::beg);

	return lines;
}



static char readField(fstream& File, char* Buffer, int length, char delimeter)
{
	int i = 0;
	char ch = '\0';
	while (File.get(ch))
	{
		if (ch == delimeter || ch == '\n') break;
		if (i < length - 1)
			*(Buffer + i++) = ch;
	}
	*(Buffer + i) = '\0';
	return ch;
}


static int strToInt(const char* str)
{
	int result = 0;
	int i = 0;
	int sign = 1;

	if (*(str) == '-')
	{
		sign = -1;
		i = 1;
	}

	while (*(str + i) >= '0' && *(str + i) <= '9')
	{
		result = (result * 10) + (*(str + i) - '0');
		i++;
	}

	return sign * result;
}


static float strToFloat(const char* str)
{
	float result = 0.0f;
	float decimal = 0.0f;
	int i = 0;
	float sign = 1.0f;

	if (*(str) == '-')
	{
		sign = -1.0f;
		i = 1;
	}

	while (*(str + i) >= '0' && *(str + i) <= '9')
	{
		result = result * 10.0f + (float)(*(str + i) - '0');
		i++;
	}

	if (*(str + i) == '.')
	{
		i++;
		float place = 0.1f;
		while (*(str + i) >= '0' && *(str + i) <= '9')
		{
			decimal += (float)(*(str + i) - '0') * place;
			place *= 0.1f;
			i++;
		}
	}

	return sign * (result + decimal);
}


int Player::loadSquad(Player*& squad, const char* filename)
{
	fstream File;
	File.open(filename);

	if (!File.is_open())
	{
		cout << "error Opening File ";
		return -1;
	}

	// Player *& squad a pointer passed by reference 

	if (squad != nullptr) delete[] squad;

	int Lines = countLine(File);
	squad = new Player[Lines];  //each line in the csv file contains one player

	int currentPlayer = 0;
	char Buffer[500];

	while (!File.eof())
	{


		readField(File, Buffer, 50, ',');
		if (*Buffer == '\0') break;
		for (int i = 0; i < 50 || *(Buffer + i) == '\0'; i++)
			squad[currentPlayer].name[i] = *(Buffer + i);

		readField(File, Buffer, 128, ',');
		squad[currentPlayer].age = strToInt(Buffer);

		readField(File, Buffer, 20, ',');
		for (int i = 0; i < 20 || *(Buffer + i) == '\0'; i++)
			squad[currentPlayer].role[i] = *(Buffer + i);

		readField(File, Buffer, 128, ',');
		squad[currentPlayer].battingAvg = strToFloat(Buffer);

		readField(File, Buffer, 128, ',');
		squad[currentPlayer].bowlingAvg = strToFloat(Buffer);

		readField(File, Buffer, 128, ',');
		squad[currentPlayer].economy = strToFloat(Buffer);

		readField(File, Buffer, 128, ',');
		squad[currentPlayer].recentForm = strToFloat(Buffer);

		readField(File, Buffer, 128, ',');
		squad[currentPlayer].fitnessLevel = strToInt(Buffer);

		readField(File, Buffer, 128, ',');
		squad[currentPlayer].experienceScore = strToFloat(Buffer);

		readField(File, Buffer, 128, ',');
		squad[currentPlayer].matchesPlayed = strToInt(Buffer);

		readField(File, Buffer, 128, ',');
		squad[currentPlayer].influenceScore = strToFloat(Buffer);

		readField(File, Buffer, 128, ',');
		squad[currentPlayer].pressureIndex = strToFloat(Buffer);

		readField(File, Buffer, 128, ',');
		squad[currentPlayer].fatigueLevel = strToInt(Buffer);

		readField(File, Buffer, 128, ',');
		squad[currentPlayer].adaptabilityRating = strToFloat(Buffer);

		readField(File, Buffer, 128, ',');
		squad[currentPlayer].partnershipScore = strToFloat(Buffer);

		squad[currentPlayer].selected = false;

		squad[currentPlayer].ArrIndex = currentPlayer;

		currentPlayer++;
	}

	File.close();
	return currentPlayer;
}

Player::Player() {

	name[0] = '\0';
	age = -1;
	role[0] = '\0';
	battingAvg = -1;
	bowlingAvg = -1;
	economy = -1;
	recentForm = -1; // 0-10.0
	fitnessLevel = -1; //0-100
	experienceScore = -1;
	matchesPlayed = -1;
	influenceScore = -1; // 0-10.0
	pressureIndex = -1; // 0-10.0
	fatigueLevel = -1; //0-100
	adaptabilityRating = -1; // 0-10.0
	partnershipScore - 1; // 0-10.0
	selected = false;
	ArrIndex = -1;
}

void Player::DisplayPlayerInfo()const {
	cout << "Name: " << name << endl
		<< "Age: " << age << endl
		<< "Role: " << role << endl
		<< "Batting average: " << battingAvg << endl
		<< "Bowling average: " << bowlingAvg << endl
		<< "Economy: " << economy << endl
		<< "Recent Form: " << recentForm << endl
		<< "Fitness Level: " << fitnessLevel << endl
		<< "Experience Score: " << experienceScore << endl
		<< "Matches played: " << matchesPlayed << endl
		<< "Infulence Score: " << influenceScore << endl
		<< "Pressure Index: " << pressureIndex << endl
		<< "Fatigue Level: " << fatigueLevel << endl
		<< "Adaptability Rating: " << adaptabilityRating << endl
		<< "Partnership Score: " << partnershipScore << endl
		<< "Is Selected: " << selected << endl
		<< "Index: " << ArrIndex << endl;
}

int getLength(const char* str) {

	if (!str)
		return 0;


	int i = 0;

	while (*(str + i) != '\0') {
		i++;
	}

	return i;

}


bool areEqual(char* s1, char* s2) {


	if (!s1 || !s2) //check for nullptrs
		return false;

	int size1 = getLength(s1);
	int size2 = getLength(s2);
	if (size1 != size2)
		return false;
	else
		for (int i = 0; i < size1; i++)
			if (*(s1 + i) != *(s2 + i))
				return false;


	return true;

}

void PlayerSelected(Player*& squad, int index)
{
	Player::collectiveFatigue += squad[index].fatigueLevel;
	if (areEqual(squad[index].role, (char*)"Batsman")) Player::batsmanSelected++;
	else if (areEqual(squad[index].role, (char*)"WicketKeeper")) Player::batsmanSelected++;
	else if (areEqual(squad[index].role, (char*)"Bowler")) Player::bowlersSelected++;
	else if (areEqual(squad[index].role, (char*)"AllRounder")) Player::AllrounderSelected++;

	Player::totalPlayersSelected++;
	if (squad[index].pressureIndex > 7.5) Player::pressureIndexCount++;
	Player::CollectiveInfluenceScore += squad[index].influenceScore;
}

void PlayerDeSelected(Player*& squad, int index)
{
	Player::collectiveFatigue -= squad[index].fatigueLevel;
	if (areEqual(squad[index].role, (char*)"Batsman")) Player::batsmanSelected--;
	else if (areEqual(squad[index].role, (char*)"WicketKeeper")) Player::batsmanSelected--;
	else if (areEqual(squad[index].role, (char*)"Bowler")) Player::bowlersSelected--;
	else if (areEqual(squad[index].role, (char*)"AllRounder")) Player::AllrounderSelected--;
	Player::totalPlayersSelected--;
	if (squad[index].pressureIndex > 7.5) Player::pressureIndexCount--;
	Player::CollectiveInfluenceScore -= squad[index].influenceScore;
}

void WorldCup(Player*& squad, const char* filename) {


	int numberOfPlayers = Player::loadSquad(squad, filename);
	int influenceFloor;


	//The collective fatigueLevel average of the squad must not exceed a threshold of 58;
	//it must be changeable during runtime.

	//bool pressureindexCondition=false;


	cout << "===========================================================================\n"
		<< "                            Welcome To the World Cup Protocol              \n"
		<< "===========================================================================\n";
	while (true)// application loop
	{

		int selection;
		cout << "Make a Selection\n"
			<< "1: Display all loaded players \n"
			<< "2: Selecte or Deselect a Player \n"
			<< "3: Edit collective Fatigue Level \n"
			<< "4: Set influence Score\n "
			<< "5: Clear Screen \n"
			<< "==================================\n"
			<< "==================================\n"
			<< "==================================\n"
			<< "Current Squad Stats: \n"
			<< "Total batsman Selected: " << Player::batsmanSelected << endl
			<< "Total Bowlers Selected: " << Player::bowlersSelected << endl
			<< "Collective Fatigue Level: " << Player::collectiveFatigue / ((Player::totalPlayersSelected != 0) ? Player::totalPlayersSelected : 1) << "\n";

		cin >> selection;

		switch (selection) {
		case 1:

		{
			//cout << "number of Players is " << numberOfPlayers << endl;
			for (int i = 0; i < numberOfPlayers; i++) {
				cout << "=============Player:" << i << "=============\n";
				squad[i].DisplayPlayerInfo();
				cout << "========================================\n";
			}

			break;
		}
		case 2:
		{
			int index;
			int select;
			cout << "Enter Index for Player you wish to select or deselect: ";
			cin >> index;

			if (index<0 || index>numberOfPlayers - 1) {
				cout << "Invalid Input !!! ";
				break;
			}

			cout << "Do you want to select or deselect This player (1:select ---- 2: deSelect): ";
			cin >> select;

			switch (select) {
			default:
				cout << "Invalid Input !!! ";
				break;
			case 1:
				if (!squad[index].SelectpLayer()) cout << "Already Selected!!! \n";
				else {
					cout << "Player Selected!!!\n";
					PlayerSelected(squad, index);

				}
				break;
			case 2:
				if (!squad[index].deSelectpLayer()) cout << "Already deSelected!!!\n ";
				else
				{
					cout << "Player deSelected!!!\n";
					PlayerDeSelected(squad, index);
				}
				break;
			}
			break;
		}

		case 3:
		{
			cout << "enter Value for collective fatigue (sum of all fatigue values) ";
			cin >> Player::collectiveFatigue;
			break;
		}


		case 4:
		{
			cout << "Enter value for Influence Floor: ";
			cin >> influenceFloor;
			Player::influenceFloor = influenceFloor;

			break;
		}
		case 5:
			cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n";//let me use cls plz T-T
			break;

		}
		ValidateSquad(influenceFloor);
	}// while loop

}

bool validateSquad(Player* squad, int count)
{
	int batsmen = 0, bowlers = 0, allrounders = 0, totalFatigue = 0, pressureCount = 0, selected = 0;

	for (int i = 0; i < count; i++)
	{
		if (!squad[i].selected) continue;
		selected++;
		totalFatigue += squad[i].fatigueLevel;
		if (areEqual(squad[i].role, (char*)"Batsman") || areEqual(squad[i].role, (char*)"WicketKeeper")) batsmen++;
		else if (areEqual(squad[i].role, (char*)"Bowler")) bowlers++;
		else if (areEqual(squad[i].role, (char*)"AllRounder")) allrounders++;
		if (squad[i].pressureIndex > 7.5f) pressureCount++;
	}

	if (Player::totalPlayersSelected == 15 && Player::batsmanSelected >= 5 && Player::bowlersSelected >= 3 && Player::AllrounderSelected >= 1 && (Player::collectiveFatigue / ((Player::totalPlayersSelected != 0) ? Player::totalPlayersSelected : 1)) < 58 && Player::pressureIndexCount >= 3 && Player::CollectiveInfluenceScore > Player::influenceFloor)
		return true;
	else return false;
} //needd for tests fk this question

bool ValidateSquad(int influenceFloor)
{

	if (Player::totalPlayersSelected == 15 && Player::batsmanSelected >= 5 && Player::bowlersSelected >= 3 && Player::AllrounderSelected >= 1 && (Player::collectiveFatigue / ((Player::totalPlayersSelected != 0) ? Player::totalPlayersSelected : 1)) < 58 && Player::pressureIndexCount >= 3 && Player::CollectiveInfluenceScore > influenceFloor) {
		cout << "\n\n\n\n\n\n\==================================== "
			<< "Accpeted"
			<< " ====================================\n\n\n\n\n\n\n";
		return true;
	}
	else return false;
}

float computeWinProbability(float strengthA, float strengthB, float conditionFactor)
{
	if (strengthA * conditionFactor > strengthB * conditionFactor) return 1.0;
	else return 0.0;
}

void ComparePlayer(Player* Pool)
{
	char op;
	int Index1;
	int Index2;

	cout << "Enter Index For Player 1 ";
	cin >> Index1;
	cout << "Enter Index For Player 2 ";
	cin >> Index2;
	cout << "Enter Operator (+, -, *, /): ";
	cin >> op;

	PlayerCard Card1(Pool[Index1]);
	PlayerCard Card2(Pool[Index2]);

	PlayerCard Result(Pool[0]);

	switch (op)
	{
	case '+':
		Result = Card1 + Card2;
		break;
	case '-':
		Result = Card1 - Card2;
		break;
	case '*':
		Result = Card1 * Card2;
		break;
	case '/':
		Result = Card1 / Card2;
		break;
	default:
		cout << "Invalid Operator\n";
		return;
	}

	cout << "Result Composite Score: " << Result.getComposite() << endl;

	if (Card1 > Card2)
		cout << Pool[Index1].name << " is better\n";
	else if (Card1 < Card2)
		cout << Pool[Index2].name << " is better\n";
	else
		cout << "Both players are equal\n";



}

void validate11(Player* Pool, int size, float PressureFloor) {
	int FatigueCount = 0.0;
	bool FatigueCheck = true;
	int totalPressure = 0.0;
	bool PressureCheck = true;
	bool BowlerCheck = Player::bowlersSelected > 3;
	bool WicketKeeperAllRounderCheck = Player::AllrounderSelected > 0;

	for (int i = 0; i < size; i++)
	{
		totalPressure += Pool[i].pressureIndex;
		if (Pool[i].fatigueLevel > 70) FatigueCount++;
		if (areEqual(Pool[i].role, (char*)"WicketKeeper")) WicketKeeperAllRounderCheck = true;
	}

	if (totalPressure < PressureFloor) PressureCheck = false;
	if (FatigueCount > 1) FatigueCheck = false;

	if (size == 11 && FatigueCheck && WicketKeeperAllRounderCheck && BowlerCheck && PressureCheck)
		cout << "Valid Squad";
	else cout << "Invalid Squad";
}

void Playing11InterFace()
{
	Player* Pool;//all players
	int size = Player::loadSquad(Pool, "players.csv");

	int SquadSize = 11;
	Player* Playing = new Player[SquadSize];
	int CurrentPlayers = 0;
	bool Exit = false;
	//set statics to zero

	Player::totalPlayersSelected = 0;
	Player::batsmanSelected = 0;
	Player::bowlersSelected = 0;
	Player::AllrounderSelected = 0;


	float pressureFloor;
	cout << "Enter Value for Pressure Floor ";
	cin >> pressureFloor;

	while (!Exit) {
		int selection;
		cout << "Make a Selection\n"
			<< "1: Display all loaded players \n"
			<< "2: Selecte or Deselect a Player \n"
			<< "3: Compare Two Players in Pool \n"
			<< "4: Set influence Score\n "
			<< "5: Clear Screen \n"
			<< "6: Validate Playing 11\n"
			<< "7: Exit\n"
			<< "==================================\n"
			<< "==================================\n"
			<< "==================================\n"
			<< "Current Squad Stats: \n"
			<< "Total batsman Selected: " << Player::batsmanSelected << endl
			<< "Total Bowlers Selected: " << Player::bowlersSelected << endl
			<< "Collective Fatigue Level: " << Player::collectiveFatigue / ((Player::totalPlayersSelected != 0) ? Player::totalPlayersSelected : 1) << "\n";

		cin >> selection;

		switch (selection) {
		case 1:

		{
			//cout << "number of Players is " << numberOfPlayers << endl;
			for (int i = 0; i < size; i++) {
				cout << "=============Player:" << i << "=============\n";
				Pool[i].DisplayPlayerInfo();
				cout << "========================================\n";
			}

			break;
		}
		case 2:
		{
			int index;
			int select;
			cout << "Enter Index for Player you wish to select or deselect: ";
			cin >> index;

			if (index<0 || index>size - 1) {
				cout << "Invalid Input !!! ";
				break;
			}

			cout << "Do you want to select or deselect This player (1:select ---- 2: deSelect): ";
			cin >> select;

			switch (select) {
			default:
				cout << "Invalid Input !!! ";
				break;
			case 1:
				if (!Pool[index].SelectpLayer()) cout << "Already Selected!!! \n";
				else {
					Playing[CurrentPlayers++] = Pool[index];
					cout << "Player Selected!!!\n";
					PlayerSelected(Pool, index);

				}
				break;
			case 2:
				if (!Pool[index].deSelectpLayer()) cout << "Already deSelected!!!\n ";
				else
				{

					cout << "Player deSelected!!!\n";
					PlayerDeSelected(Pool, index);
				}
				break;
			}
			break;
		}

		case 3:
		{
			ComparePlayer(Pool);
			break;
		}



		case 5:
			cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n";//let me use cls plz T-T
			break;

		case 6:
			validate11(Pool, size, pressureFloor);
			break;
		case 7:
			Exit = true;
			break;
		}


	}// while loop


}


Player PlayerCard::getPlayer() const
{
	return player;
}

PlayerCard PlayerCard::operator+(const PlayerCard& other) const
{
	float composite = ((this->player.battingAvg + other.player.battingAvg) / 2) * ((this->player.recentForm + other.player.recentForm) / 2) + this->player.partnershipScore * other.player.partnershipScore;
	PlayerCard Return(this->player);
	Return.compositeScore = composite;
	return Return;
}

PlayerCard PlayerCard::operator-(const PlayerCard& other) const
{
	float composite = (this->player.recentForm - other.player.recentForm) * 3 + (this->player.pressureIndex - other.player.pressureIndex) * 2.5f - (this->player.fatigueLevel - other.player.fatigueLevel) / 15.0f;
	PlayerCard Return(this->player);
	Return.compositeScore = composite;
	return Return;
}


PlayerCard PlayerCard::operator*(const PlayerCard& other) const
{
	float composite = ((50.0f / (this->player.bowlingAvg == 0.0f ? 1.0f : this->player.bowlingAvg)) + (50.0f / (other.player.bowlingAvg == 0.0f ? 1.0f : other.player.bowlingAvg)) + (this->player.pressureIndex * other.player.pressureIndex) / 10.0f - (this->player.fatigueLevel + other.player.fatigueLevel) / 25.0f);
	PlayerCard Return(this->player);
	Return.compositeScore = composite;
	return Return;
}

PlayerCard PlayerCard::operator/(const PlayerCard& other) const
{
	float composite = (this->player.recentForm / (other.player.recentForm == 0.0f ? 1.0f : other.player.recentForm)) * 4.0f + (this->player.pressureIndex / (other.player.pressureIndex == 0.0f ? 1.0f : other.player.pressureIndex)) * 3.5f + (this->player.partnershipScore / (other.player.partnershipScore == 0.0f ? 1.0f : other.player.partnershipScore)) * 2.0f;
	PlayerCard Return(this->player);
	Return.compositeScore = composite;
	return Return;
}

bool PlayerCard::operator>(const PlayerCard& other) const
{
	return this->compositeScore > other.compositeScore;
}

bool PlayerCard::operator<(const PlayerCard& other) const
{
	return this->compositeScore < other.compositeScore;
}

bool PlayerCard::operator==(const PlayerCard& other) const
{
	return this->compositeScore == other.compositeScore;

}

PlayerCard::PlayerCard(Player player)
{
	this->player = player;
	this->compositeScore = computeComposite();
}

float PlayerCard::getComposite()const { return compositeScore; }


void PlayerCard::display() const {
	player.DisplayPlayerInfo();
	cout << "Composite Score: " << compositeScore << endl;
}

float PlayerCard::computeComposite() const {
	return (this->player.battingAvg + this->player.bowlingAvg + this->player.economy + this->player.recentForm + this->player.fitnessLevel + this->player.experienceScore + this->player.influenceScore + this->player.pressureIndex + this->player.adaptabilityRating + this->player.partnershipScore) / 10.0f;
}