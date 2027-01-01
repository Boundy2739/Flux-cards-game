// flux_cards_start.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <cstdlib> // Needed for rand() and srand()
#include <ctime>   // Needed for time()
#include <vector> //need for vectors
#include <algorithm> //needed for the random shuffle
#include <map>
#include <windows.h>


using namespace std;
struct Card {
	char value;
	string suit;
	bool charge;
	
	
	

};
struct Player {
	int score;
	vector <Card*> hand;
	Card* selected_card;

	void output_selected_card(){

	cout<<selected_card->value << " " <<selected_card->suit << " " <<selected_card->charge <<endl;
	}

};



bool get_charge(int counter);
string get_suit();
char get_value();
void create_deck(vector <Card*>& flux_deck);
void shuffle_cards(vector <Card*>& flux_deck, vector <Card*>& used_cards);
void test_shuffle(vector <Card*>& flux_deck); //this function is only for demo purposes
void play_game(vector <Card*>& flux_deck, int& round_number, vector <Card*>& used_cards);
int get_card_value(char card_value);
int increase_round();
vector<Card*> give_random_cards(vector <Card*>& flux_deck);
int value_comparison(Card* human_card, Card* computer_card);
int suit_comparison(Card* human_cards, Card* computer_cards, int round_number);
int charge_comparison(int round_number, Card* human_cards, Card* computer_cards);
void compare_cards(Player* human, Player* computer, int round_number);
void adjust_card_value(int round_number,Card* &card);
void select_cards(Card*& player_selected_card, vector <Card*>& human_cards);
void computer_select_cards(int round_number, Card*& computer_selected_card, vector <Card*>& computer_cards);
bool check_cards_to_play(Card* card);
bool isEvenRound(int round_number);
bool is_card_unique(Card* new_card, Card* old_card);
void discard_cards(vector <Card*>& used_cards, vector <Card*>& player_hand, Card*& played_card);
void triple_endl();
void sleep(int value);
bool safe_cards(int round_number, vector<Card*>& computer_cards);
void add_new_card(vector <Card*>& player_hand, vector<Card*>& flux_deck);
void output_card_values(Card* card);
bool all_cards_played(vector<Card*>& flux_deck,Player* human, Player* computer);


int main()
{

	// Get a different random number each time the program runs
	srand(time(0));
	//create a vector of pointers to a card struct
	//in real life we do not make copies of cards as we play, so it makes sense to use pointers
	vector<Card*> flux_deck;
	vector<Card*> used_cards;

	//populate the vector with cards
	create_deck(flux_deck);

	//shuffle the cards
	/*cout << "Before Shuffle" << endl;
	//test with the first few
	test_shuffle(flux_deck);

	shuffle_cards(flux_deck);
	cout << "After Shuffle" << endl;
	test_shuffle(flux_deck);*/
	int round_number = 1;
	play_game(flux_deck, round_number, used_cards);

}

void play_game(vector <Card*>& flux_deck, int& round_number, vector <Card*>& used_cards) {
	cout<<"Game starts"<<endl;
	sleep(1);
	Player* human_player = new Player();
	Player* computer_player = new Player();
	human_player->score = 0;
	computer_player->score = 0;
	human_player->hand = give_random_cards(flux_deck);
	computer_player->hand = give_random_cards(flux_deck);

	// For loop for round counter

	for (round_number; round_number <= 40; round_number++) {
		cout << "Round " << round_number << endl;
		sleep(2);
		select_cards(human_player->selected_card,human_player->hand);
		sleep(3);
		computer_select_cards(round_number, computer_player->selected_card, computer_player->hand);

		adjust_card_value(round_number, human_player->selected_card);
		adjust_card_value(round_number, computer_player->selected_card);
		sleep(2);
		cout<<"The new value of the card you played is now: ";
		human_player->output_selected_card();
		sleep(1);
		cout<<"The new value of the card the computer played is now: ";
		computer_player->output_selected_card();
		compare_cards(human_player, computer_player, round_number);
		
		
		sleep(2);
		discard_cards(used_cards, human_player->hand, human_player->selected_card);
		discard_cards(used_cards, computer_player->hand, computer_player->selected_card);

		add_new_card(human_player->hand, flux_deck);
		add_new_card(computer_player->hand, flux_deck);
		cout<<"Both players have received a new card "<<endl;
		cout<<"Scores after the round: "<<endl;
		cout<<"You: "<<human_player->score<<endl;
		cout<<"Computer: "<<computer_player->score<<endl;
		cout<<"\n";
		cout<<"\n";
		cout<<"Cards left in the main deck: "<< flux_deck.size()<<endl;
		cout<<"Cards discarded: "<<used_cards.size()<<endl;
		triple_endl();
		while(all_cards_played(flux_deck,human_player,computer_player)){
			char choice;
			cout<<"There no cards left in the main pile"<<endl;
			cout<<"And both players run out of cards to play"<<endl;
			sleep(2);
			cout<<"You can end the game or continue"<<endl;
			cout<<"the discarded cards will be shuffled and moved to the main pile if you want to keep playing"<<endl;
			cout<<"Do you want to continue playing? Y/N: ";
			cin>>choice;
			if (toupper(choice) == 'Y'){
				cout<<"The game continues"<<endl;
				sleep(2);
				cout<<"Shuffling cards"<<endl;
				sleep(3);
				shuffle_cards(flux_deck,used_cards);
				sleep(2);
				cout<<"Cards shuffled"<<endl;
				sleep(1);
				cout<<"Giving cards to player"<<endl;	
				human_player->hand = give_random_cards(flux_deck);
				sleep(1);
				cout<<"Giving cards to computer"<<endl;
				computer_player->hand = give_random_cards(flux_deck);
				sleep(1);
			}
			else if (toupper(choice) == 'N'){
				cout<<"Game over";
				sleep(2);
				cout<<"Final scores: ";
				sleep(2);
				cout<<"Player: "<<human_player->score<<endl;
				cout<<"Computer: "<<computer_player->score<<endl;
				sleep(4);
				break;
			}
			else{
				cout<<"Insert Y or N"<<endl;
			}
		}
		if(human_player->score >= 20){
			cout<<"Game over!"<<endl;
			cout<<"You win!";
			sleep(2);
			cout<<"Final scores: ";
			cout<<"Player: "<<human_player->score<<endl;
			cout<<"Computer: "<<computer_player->score<<endl;
			sleep(10);
			break;
		}
		else if(computer_player->score >= 20){
			cout<<"Game over!"<<endl;
			cout<<"You lost!";
			sleep(2);
			cout<<"Final scores: ";
			cout<<"Player: "<<human_player->score<<endl;
			cout<<"Computer: "<<computer_player->score<<endl;
			sleep(10);
			break;
		}

	}




}

int get_card_value(char the_card_value) {
	int int_value;
	switch (the_card_value) {
	case 'A':
		int_value = 1;
		break;
	case 'B':
		int_value = 2;
		break;
	case 'C':
		int_value = 3;
		break;
	case 'D':
		int_value = 4;
		break;
	case 'E':
		int_value = 5;
		break;
	}
	return int_value;
}
///Creates main deck with 50 cards
/// @param flux_deck - Main deck initially empty
void create_deck(vector <Card*>& flux_deck) {
	bool charge;
	string suit;
	char value;

	const int max_attempts = 5000;

	for (int i = 0; i < max_attempts && flux_deck.size() < 10; i++) {

		value = get_value();
		suit = get_suit();
		charge = get_charge(i);
		bool unique_card = true;

		//put a new card on the heap and assign it to a pointer
		Card* new_card = new Card{ value, suit, charge };
		
		// Iterates through the flux deck
		//Checks that the new card has a different planet,value and charge combo than the current card in the deck
		//The loop breaks as soon it finds that the new card has an identical combination to a card already in the deck
		for (Card* old_card : flux_deck) {

			if (is_card_unique(new_card, old_card)) {
				unique_card = true;
			}
			else {
				unique_card = false;
				delete new_card;
				break;
			}
		}
		
		//The new card is added to the deck if it is unique
		if (unique_card) {
			flux_deck.push_back(new_card);
		}
	}
	/*for (int i = 0; i < flux_deck.size(); i++) {
		cout << flux_deck[i] << " " << flux_deck[i]->value << " " << flux_deck[i]->suit << " " << flux_deck[i]->charge << endl;
	}*/
}

/// Checks that the new card has a unique combination of value, suit and charge before adding it to the deck
/// @param new_card - New card created
/// @param old_card - Old card that is already part of the deck
/// @return - Return result of the comparison
bool is_card_unique(Card* new_card, Card* old_card) {
	return new_card->value != old_card->value || new_card->suit != old_card->suit || new_card->charge != old_card->charge;
}
void test_shuffle(vector <Card*>& flux_deck) {
	//notice the two different ways of writing the values of the cards
	for (int i = 0; i < 5; i++) {
		cout << flux_deck[i]->value << " of " << (*flux_deck[i]).suit << " with a " << (*flux_deck[i]).charge << " charge" << endl;
	}
}

//we send in a vector of points - no need to return a value
void shuffle_cards(vector <Card*>& flux_deck, vector <Card*>& used_cards) {
	flux_deck = used_cards;
	used_cards.clear();
	random_shuffle(flux_deck.begin(), flux_deck.end());
}

//return the value for each card
char get_value() {
	char values[5] = {'A','B','C','D','E'};
	int randomNum = rand() % 5;
	return values[randomNum];
}

//return the suit for each card
string get_suit() {
	string suits[5] = { "Mercury", "Venus", "Mars", "Jupiter", "Saturn" };
	// Generate a random number between 0 and 4
	int randomNum = rand() % 5;
	return suits[randomNum];
}

//get the charge for each card
bool get_charge(int counter) {
	bool theCharge;

	if (counter % 2 == 0) {
		theCharge = true;
	}
	else {
		theCharge = false;
	}
	return theCharge;
}
/// Randomly picks five cards from the main deck and assign them to the players
/// The cards picked are removed from flux_deck vector
/// @param flux_deck - Main deck
/// @return - Returns a vector with 5 cards
vector<Card*> give_random_cards(vector <Card*>& flux_deck) {
	vector<Card*> deck;
	for (int i = 0; i < 5; i++) {
		int randomNum = rand() % flux_deck.size();
		deck.push_back(flux_deck[randomNum]);
		flux_deck.erase(flux_deck.begin() + randomNum);
	}

	return deck;
}


void compare_cards(Player* human, Player* computer, int round_number) {
	switch (value_comparison(human->selected_card, computer->selected_card)) {
	case 0:
		cout << "Human scores!" << endl;
		human->score++;
		break;
	case 1:
		cout << "Computer scores!" << endl;
		computer->score++;
		break;
	case 2:
		cout << "The suits will be compared" << endl;
		switch (suit_comparison(human->selected_card, computer->selected_card, round_number)) {
		case 0:
			cout << "Human scores!" << endl;
			human->score++;
			break;
		case 1:
			cout << "Computer scores!" << endl;
			computer->score++;
			break;
		case 2:

			switch (charge_comparison(round_number, human->selected_card, computer->selected_card)) {
			case 0:
				cout << "Human scores!" << endl;
				human->score++;
				break;
			case 1:
				cout << "Computer scores!" << endl;
				computer->score++;
				break;
			case 2:
				cout << "Both players score!" << endl;
				human->score++;
				computer->score++;
				break;


			};
			break;
		}

		break;
	}

}
/// compares the values of the cards
/// @param human_card - card selected by the human player
/// @param computer_card - card selected by the human player  
/// @return Result of the comparison: 0 player wins, 1 computer wins, 2 tie
int value_comparison(Card* human_card, Card* computer_card) {
	if (human_card->value <= 'A' && computer_card->value <= 'A') {
		cout << "Draw: both cards have the value A" << endl;
		return 2;
	}
	else if (human_card->value >= 'E' && computer_card->value >= 'E') {
		cout << "Draw: both cards have the value E" << endl;
		return 2;
	}
	else if (computer_card->value >= 'E') {
		cout << "Human wins" << endl;
		return 0;
	}
	else if (human_card->value >= 'E') {
		cout << "Computer wins!" << endl;
		return 1;
	}
	else if (computer_card->value <= 'A') {
		cout << "Human wins!" << endl;
		return 0;
	}
	else if (human_card->value <= 'A') {
		cout << "Computer wins!" << endl;
		return 1;
	}
	else {
		cout << "Draw: no cards went beyond value A or E" << endl;

		return 2;
	}


}

int suit_comparison(Card* human_card, Card* computer_card, int round_number) {
	string suits[5] = { "Jupiter","Saturn","Mercury","Venus","Mars" };
	int numSuits = sizeof(suits) / sizeof(suits[0]);
	int idx;
	for (idx = 0; idx < numSuits; idx++) {
		if (suits[idx] == human_card->suit) {
			break;
		}
	}
	int front_suit1 = (idx + 1) % numSuits;
	int front_suit2 = (idx + 2) % numSuits;
	int back_suit1 = (idx - 1 + numSuits) % numSuits;
	int back_suit2 = (idx - 2 + numSuits) % numSuits;

	if (computer_card->suit == suits[front_suit1]) {
		cout << "Narrow loss" << endl;
		adjust_card_value(round_number, computer_card);
		return value_comparison(human_card, computer_card);

	}
	else if (computer_card->suit == suits[front_suit2]) {
		cout << "Decisive loss" << endl;
		adjust_card_value(round_number, computer_card);
		adjust_card_value(round_number, computer_card);
		return value_comparison(human_card, computer_card);

	}
	else if (computer_card->suit == suits[back_suit1]) {
		cout << "Narrow win" << endl;
		adjust_card_value(round_number, human_card);
		return value_comparison(human_card, computer_card);

	}
	else if (computer_card->suit == suits[back_suit2]) {
		cout << "Decisive win" << endl;
		adjust_card_value(round_number, human_card);
		adjust_card_value(round_number, human_card);
		return value_comparison(human_card, computer_card);
	}
	else {
		cout << "Draw same suit" << endl;
		return 2;

	}

};
//compares the charge of the cards 
/// @return Result of the comparison: 0 player wins, 1 computer wins, 2 tie
int charge_comparison(int round_number, Card* human_cards, Card* computer_cards) {

	if (human_cards->charge == computer_cards->charge) {
		cout << "Draw: Both players have the same charge!" << endl;
		return 2;
	}
	else if (round_number % 2 == 0) {
		cout << "This is an even numbered round, so cards with positive charge will win" << endl;
		if (human_cards->charge == true) {
			cout << "Human has positive charge " << endl;
			return 0;
		}
		else if (computer_cards->charge == true) {
			cout << "Computer has positive charge " << endl;
			return 1;
		}
	}
	else {
		cout << "This is an odd numbered round, so cards with negative charge will win" << endl;
		if (human_cards->charge == false) {
			cout << "Human has negative charge " << endl;
			return 0;
		}
		else if (computer_cards->charge == false) {
			cout << "Computer has negative charge " << endl;
			return 1;
		}
	}
}
//Increase/decrease the card value every time the round starts
void adjust_card_value(int round_number, Card* &card) {
	if (round_number % 2 == 0) {
		cout << "This an even-numbered round so the cards value will be increased " << endl;
		card->value++;
	}
	else {
		cout << "This an odd-numbered round so the cards value will be decreased " << endl;
		card->value--;
	}
}

//Lets the player select one of the five cards given
void select_cards(Card*& player_selected_card, vector <Card*>& human_cards) {
	cout << "Your cards: " << endl;
	int i = 1;
	for (Card* card : human_cards) {
		cout<<i<<": " << card->value << " " << card->suit << " " << card->charge << endl;
		i++;
	}
	sleep(2);
	int player_choice;
	cout << "Select a card: ";
	while (!(cin >> player_choice) || player_choice < 1 || player_choice > 5) { 
 	 	cout << "Invalid input. Insert a number between 1-5: ";
  		cin.clear();
 		cin.ignore(10000, '\n');
	}
	cout << human_cards[player_choice - 1] << endl;
	player_selected_card = human_cards[player_choice - 1];
	cout << player_selected_card << endl;
	cout << "You have selected the card: " << player_selected_card->value << " " << player_selected_card->suit << " " << player_selected_card->charge << endl;
	sleep(2);

}
// Checks if the number of the round is even and returns the result
bool isEvenRound(int round_number) {
	return round_number % 2 == 0;
}
//selects the card for the computer player
void computer_select_cards(int round_number, Card*& computer_selected_card, vector<Card*>& computer_cards) {
	//Creates a vector that holds only cards that are safe to play during the round
	vector<Card*> possible_choices;
	cout << "Possible computer choices: " << endl;
	
	//checks if the computer has at least one safe card for the round
	if (safe_cards(round_number, computer_cards)) {
		//If the round is even cards with value D or E are considered unsafe
		if (isEvenRound(round_number)) {
			for (int i = 0; i < computer_cards.size(); i++) {
				if (computer_cards[i]->value < 'D') {
					possible_choices.push_back(computer_cards[i]);
				};

			}
		}
		else {
			for (int i = 0; i < computer_cards.size(); i++) {
				//If the round is odd cards with value A or B are considered unsafe
				if (computer_cards[i]->value > 'B') {
					possible_choices.push_back(computer_cards[i]);
				};

			}
		}

		for (Card* card : possible_choices) {
			cout << card->value << " " << card->suit << " " << card->charge << endl;
		}
		int randNum = rand() % possible_choices.size();
		computer_selected_card = possible_choices[randNum];
		cout << "Computer chose the card: ";
		cout << computer_selected_card->value << " " << computer_selected_card->suit << " " << computer_selected_card->charge << endl;
		sleep(2);
	}
	//If the computer has no safe cards at hand, it will be forced to play unsafe cards during the round
	else {
		for (Card* card : computer_cards) {
			cout << card->value << " " << card->suit << " " << card->charge << endl;
		}
		int randNum = rand() % computer_cards.size();
		computer_selected_card = computer_cards[randNum];
		cout << "Computer chose the card: ";
		cout << computer_selected_card->value << " " << computer_selected_card->suit << " " << computer_selected_card->charge << endl;
		sleep(2);
	}


}

//This returns a true value if at least one safe card is found inside the computer's hand
bool safe_cards(int round_number, vector<Card*>& computer_cards) {
	if (isEvenRound(round_number)) {
		for (int i = 0; i < computer_cards.size(); i++) {
			if (computer_cards[i]->value < 'D') {
				return true;
			}
		}
	}
	if (!isEvenRound(round_number)) {
		for (int i = 0; i < computer_cards.size(); i++) {
			if (computer_cards[i]->value > 'B') {
				return true;
			}
		}
	}
	return false;

}
//Removes the cards played from the player's hand and then add them to a discarded pile
void discard_cards(vector <Card*>& used_cards, vector <Card*>& player_hand, Card*& played_card) {
	for (int i = 0; i < player_hand.size(); i++) {

		if (player_hand[i] == played_card) {
			vector<Card*>::iterator it = player_hand.begin();
			cout << "The card: " << played_card->value << " " << played_card->suit << " " << played_card->charge << " , has been played" << endl;
			advance(it, i);
			used_cards.push_back(player_hand[i]);
			player_hand.erase(it);
			played_card = nullptr;
			cout << "The card has been removed from the player's hand" << endl;
			break;
		}

	}


}
//Gives a new card to both players
void add_new_card(vector <Card*>& player_hand, vector<Card*>& flux_deck) {
	if (flux_deck.size() > 0) {
		player_hand.push_back(flux_deck[flux_deck.size() - 1]);
		flux_deck.erase(flux_deck.end() - 1);
	}
	else{
		cout<<"There are no cards left in the main pile"<<endl;
		sleep(3);
	}
}
//Makes 3 new empty lines
void triple_endl() {
	cout <<"\n";
	cout <<"\n";
	cout <<"\n";
}
void sleep(int value) {

	Sleep(value * 1000);

}
void output_card_values(Card* card){

	cout<<card->value << " " << card->suit << " " << card->charge <<endl;
}
bool all_cards_played(vector<Card*>& flux_deck,Player* human, Player* computer){
return flux_deck.size() == 0 && human->hand.size() == 0 && computer->hand.size() == 0;
}