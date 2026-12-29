#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
using namespace std;

int main()
{
	std::vector<int> mainDeck = {};
	for (int copy = 0; copy < 4; ++copy)
	{
		for (int value = 1; value <= 10; ++value)
		{
			mainDeck.push_back(value);
		}
	}
	std::vector<int> player1Deck = { -1,-2,-3,-4, 1,2,3,4,5,5 };
	std::vector<int> player2Deck = { -1,-2,-3,-4, 1,2,3,4,5,5 };

	std::random_device randomDevice;
	std::mt19937 generator(randomDevice());
	std::shuffle(mainDeck.begin(), mainDeck.end(), generator);
	std::shuffle(player1Deck.begin(), player1Deck.end(), generator);
	std::shuffle(player2Deck.begin(), player2Deck.end(), generator);

	std::vector<int> player1Hand;
	int player1NextCard = 0;
	for (int i = 0; i < 4; ++i)
	{
		player1Hand.push_back(player1Deck[player1NextCard]);
		player1NextCard++;
	}

	std::vector<int> player2Hand;
	int player2NextCard = 0;
	for (int i = 0; i < 4; ++i)
	{
		player2Hand.push_back(player2Deck[player2NextCard]);
		player2NextCard++;
	}

	int mainDeckNextCard = 0;

	int player1Score = 0;
	int player2Score = 0;
	int player1CardsPlayed = 0;
	int player2CardsPlayed = 0;

	bool player1Stands = false;
	bool player2Stands = false;
	bool player1Bust = false;
	bool player2Bust = false;

	int player1SetsWon = 0;
	int player2SetsWon = 0;
	bool setOver = false;
	bool validChoice = false;
	int action;
	int chosenCard;

	while (!setOver)
	{
		//Player 1's Turn Begins
		if (!player1Stands)
		{
			player1Score += mainDeck[mainDeckNextCard];
			mainDeckNextCard++;
			player1CardsPlayed++;

			if (player1CardsPlayed == 9 && player1Score <= 20)
			{
				player1SetsWon++;
				setOver = true;
				std::cout << "Player 1 Wins the Set!" << std::endl;
			}
			if (setOver == false)
			{
				std::cout << "Player 1's Hand: ";
				for (const auto& card : player1Hand)
				{
					std::cout << card << " ";
				}
				std::cout << std::endl;
				std::cout << "Player 1's Score " << player1Score << std::endl;
				std::cout << "1. Play a card\n";
				std::cout << "2. Stand\n";
				std::cout << "3. End Turn\n";
				std::cin >> action;
				if (action == 1)
				{
					validChoice = false;
					while (validChoice == false)
					{
						std::cout << "Please choose a card to play from your hand: ";
						std::cin >> chosenCard;
						auto cardPosition = std::find(player1Hand.begin(), player1Hand.end(), chosenCard);
						if (cardPosition != player1Hand.end())
						{
							player1Score += chosenCard;
							player1CardsPlayed++;
							player1Hand.erase(cardPosition);
							validChoice = true;
							std::cout << "Player 1's Score: " << player1Score << std::endl;
						}
					}
					if (player1Score <= 20 && player1CardsPlayed < 9)
					{
						int afterCardAction;
						std::cout << "1. Stand\n";
						std::cout << "2. End Turn\n";
						std::cin >> afterCardAction;
						if (afterCardAction == 1)
						{
						 player1Stands = true;
						 std::cout << "Player 1 Stands!" << std::endl;
						}
						else
						{
					 	 std::cout << "Player 1 Ends Turn." << std::endl; //Ends Turn. No Message Necessary.
					    }
					}
				}
				else if (action == 2)
				{
					player1Stands = true;
					std::cout << "Player 1 Stands!" << std::endl;
				}
				else if (action == 3)
				{
					std::cout << "Player 1 Ends Turn." << std::endl; //Ends Turn. No Message Necessary.
				}
				if (player1Score > 20)
				{
					player1Bust = true;
					player2SetsWon++;
					setOver = true;
					std::cout << "Player 1 Bust!: " << player1Score << std::endl;
				}
				else if (player1CardsPlayed == 9)
				{
					player1SetsWon++;
					setOver = true;
					std::cout << "Player 1 Wins the Set!" << std::endl;
				}
			}
		}
			//Player 2's Turn Begins
		
		if (!setOver && !player2Stands)
		{
			player2Score += mainDeck[mainDeckNextCard];
			mainDeckNextCard++;
			player2CardsPlayed++;
			if (player2CardsPlayed == 9 && player2Score <= 20)
			{
				player2SetsWon++;
				setOver = true;
				std::cout << "Player 2 Wins the set! " << std::endl;
			}
			if (setOver == false)
			{
				std::cout << "Player 2's Hand: ";
				for (const auto& card : player2Hand)
				{
					std::cout << card << " ";
				}
				std::cout << std::endl;
				std::cout << "Player 2's Score: " << player2Score << std::endl;
				std::cout << "1. Play a card\n";
				std::cout << "2. Stand.\n";
				std::cout << "3. End Turn\n";
				std::cin >> action;
				if (action == 1)
				{
					validChoice = false;
					while (validChoice == false)
					{
						std::cout << "Please choose a card to play from hand." << std::endl;
						std::cin >> chosenCard;
						auto cardPosition = std::find(player2Hand.begin(), player2Hand.end(), chosenCard);
						if (cardPosition != player2Hand.end())
						{
							player2Score += chosenCard;
							player2CardsPlayed++;
							player2Hand.erase(cardPosition);
							validChoice = true;
							std::cout << "Player 2's Score: " << player2Score << std::endl;
						}
					}
					if (player2Score <= 20 && player2CardsPlayed < 9)
					{
						int afterCardAction;
						std::cout << "1. Stand\n";
						std::cout << "2. End Turn\n";
						std::cin >> afterCardAction;
						if (afterCardAction == 1)
						{
							player2Stands = true;
							std::cout << "Player 2 Stands!" << std::endl;
						}
						else
						{
							std::cout << "Player 2 Ends Turn." << std::endl; //Ends Turn. No Message Necessary.
						}
					}
				}
						else if (action == 2)
						{
							player2Stands = true;
							std::cout << "Player 2 Stands!" << std::endl;
						}
						if (player2Score > 20)
						{
							player2Bust = true;
							player1SetsWon++;
							setOver = true;
							std::cout << "Player 2 Bust!: " << player2Score << std::endl;
						}
						else if (player2CardsPlayed == 9)
						{
							player2SetsWon++;
							setOver = true;
							std::cout << "Player 2 Wins the Set!" << std::endl;
						}
						else if (action == 3)
						{
							std::cout << "Player 2 Ends Turn." << std::endl; //Ends Turn. No Message Necessary.											
						}
			}
		}
		if (!setOver && player1Stands && player2Stands)
		{
			if (player1Score > player2Score)
			{
				player1SetsWon++;
				setOver = true;
				std::cout << "Player 1 Wins the Set!" << std::endl;
			}
			else if (player2Score > player1Score)
			{
				player2SetsWon++;
				setOver = true;
				std::cout << "Player 2 Wins the Set!" << std::endl;
			}
			else
			{
				std::cout << "The Set is a Tie!" << std::endl;
				setOver = true;
			}
		}
	}
	return 0;
}