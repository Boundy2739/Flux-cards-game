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

};

bool get_charge(int counter);
string get_suit();
char get_value();
void create_deck(vector <Card*>& flux_deck);
void shuffle_cards(vector <Card*>& flux_deck);
void test_shuffle(vector <Card*>& flux_deck); //this function is only for demo purposes
void play_game(vector <Card*>& flux_deck, int& round_number, vector <Card*>& used_cards);
int get_card_value(char card_value);
int increase_round();
vector<Card*> give_random_cards(vector <Card*>& flux_deck);
int value_comparison(Card* human_cards, Card* computer_cards);
int suit_comparison(Card* human_cards, Card* computer_cards, int round_number);
int charge_comparison(int round_number, Card* human_cards, Card* computer_cards);
void compare_cards(Card* human_cards, Card* computer_cards, int& player_score, int& computer_score, int round_number);
void adjust_card_value(int round_number, char& card_value);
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
	Player* human_player;
	Player* computer_player;
	int player_score = 0;
	int computer_score = 0;
	vector<Card*> computer_cards = give_random_cards(flux_deck);
	vector<Card*> human_cards = give_random_cards(flux_deck);
	Card* player_selected_card;
	Card* computer_selected_card;


	/*cout<<"Computer's cards: "<<endl;
	for(Card* card : computer_cards){
		cout<<card->value<<" "<< card->suit<< " "<< card->charge<<endl ;
	}
	cout<<endl;*/




	/*cout<<"Remaining computer cards: "<<endl;
	for(Card* card : computer_cards){
		cout<<card->value<<" "<< card->suit<< " "<< card->charge<<endl ;
	}*/
	// For loop for round counter

	for (round_number; round_number <= 20; round_number++) {
		cout << "Round " << round_number << endl;
		sleep(3);
		select_cards(player_selected_card, human_cards);
		sleep(3);
		computer_select_cards(round_number, computer_selected_card, computer_cards);

		adjust_card_value(round_number, player_selected_card->value);
		adjust_card_value(round_number, computer_selected_card->value);
		sleep(2);
		compare_cards(player_selected_card, computer_selected_card, player_score, computer_score, round_number);
		cout << "After round :" << endl;
		cout << player_selected_card->value << " " << player_selected_card->suit << " " << player_selected_card->charge << endl;
		cout << computer_selected_card->value << " " << computer_selected_card->suit << " " << computer_selected_card->charge << endl;
		cout << endl;
		cout << "Scores: " << endl;
		cout << "Human: " << player_score << endl;
		cout << "Computer: " << computer_score << endl;
		sleep(2);
		discard_cards(used_cards, human_cards, player_selected_card);
		discard_cards(used_cards, computer_cards, computer_selected_card);

		cout << "Remaining human cards: " << endl;
		for (Card* card : human_cards) {
			cout << card->value << " " << card->suit << " " << card->charge << endl;
		}
		add_new_card(human_cards, flux_deck);
		add_new_card(computer_cards, flux_deck);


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

void create_deck(vector <Card*>& flux_deck) {
	bool charge;
	string suit;
	char value;

	for (int i = 0; i < 50; i++) {

		value = get_value();
		suit = get_suit();
		charge = get_charge(i);
		bool unique_card = false;

		//put a new card on the heap and assign it to a pointer

		Card* new_card = new Card{ value, suit, charge };
		if (flux_deck.size() < 1) {
			flux_deck.push_back(new_card);
		}
		for (Card* old_card : flux_deck) {

			if (is_card_unique(new_card, old_card)) {
				unique_card = true;



			}
			else {

				unique_card = false;
				break;

			}

		}
		if (unique_card) {
			flux_deck.push_back(new_card);
		}




	}
	/*for (int i = 0; i < flux_deck.size(); i++) {
		cout << flux_deck[i] << " " << flux_deck[i]->value << " " << flux_deck[i]->suit << " " << flux_deck[i]->charge << endl;
	}*/
}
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
void shuffle_cards(vector <Card*>& flux_deck) {
	random_shuffle(flux_deck.begin(), flux_deck.end());
}

//return the value for each card
char get_value() {
	char values[5] = { 'A', 'B', 'C', 'D', 'E' };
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
vector<Card*> give_random_cards(vector <Card*>& flux_deck) {
	vector<Card*> deck;
	for (int i = 0; i < 5; i++) {
		int randomNum = rand() % flux_deck.size();
		deck.push_back(flux_deck[randomNum]);
		flux_deck.erase(flux_deck.begin() + randomNum);
	}

	return deck;
}


void compare_cards(Card* human_card, Card* computer_card, int& player_score, int& computer_score, int round_number) {
	switch (value_comparison(human_card, computer_card)) {
	case 0:
		cout << "Human scores!" << endl;
		player_score++;
		break;
	case 1:
		cout << "Computer scores!" << endl;
		computer_score++;
		break;
	case 2:
		cout << "The suits will be compared" << endl;
		switch (suit_comparison(human_card, computer_card, round_number)) {
		case 0:
			cout << "Human scores!" << endl;
			player_score++;
			break;
		case 1:
			cout << "Computer scores!" << endl;
			computer_score++;
			break;
		case 2:

			switch (charge_comparison(round_number, human_card, computer_card)) {
			case 0:
				cout << "Human scores!" << endl;
				player_score++;
				break;
			case 1:
				cout << "Computer scores!" << endl;
				computer_score++;
				break;
			case 2:
				cout << "Both players score!" << endl;
				player_score++;
				computer_score++;
				break;


			};
			break;
		}

		break;
	}

}

int value_comparison(Card* human_cards, Card* computer_cards) {
	if (human_cards->value <= 'A' && computer_cards->value <= 'A') {
		cout << "Draw: both cards have the value A" << endl;
		return 2;
	}
	else if (human_cards->value >= 'E' && computer_cards->value >= 'E') {
		cout << "Draw: both cards have the value E" << endl;
		return 2;
	}
	else if (computer_cards->value >= 'E') {
		cout << "Human wins" << endl;
		return 0;
	}
	else if (human_cards->value >= 'E') {
		cout << "Computer wins!" << endl;
		return 1;
	}
	else if (computer_cards->value <= 'A') {
		cout << "Human wins!" << endl;
		return 0;
	}
	else if (human_cards->value <= 'A') {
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
		adjust_card_value(round_number, computer_card->value);
		return value_comparison(human_card, computer_card);

	}
	else if (computer_card->suit == suits[front_suit2]) {
		cout << "Decisive loss" << endl;
		adjust_card_value(round_number, computer_card->value);
		adjust_card_value(round_number, computer_card->value);
		return value_comparison(human_card, computer_card);

	}
	else if (computer_card->suit == suits[back_suit1]) {
		cout << "Narrow win" << endl;
		adjust_card_value(round_number, human_card->value);
		return value_comparison(human_card, computer_card);

	}
	else if (computer_card->suit == suits[back_suit2]) {
		cout << "Decisive win" << endl;
		adjust_card_value(round_number, human_card->value);
		adjust_card_value(round_number, human_card->value);
		return value_comparison(human_card, computer_card);
	}
	else {
		cout << "Draw same suit" << endl;
		return 2;

	}

};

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
void adjust_card_value(int round_number, char& card_value) {
	if (round_number % 2 == 0) {
		cout << "This an even-numbered round so the cards value will be increased " << endl;
		card_value++;
	}
	else {
		cout << "This an odd-numbered round so the cards value will be decreased " << endl;
		card_value--;
	}
}
void select_cards(Card*& player_selected_card, vector <Card*>& human_cards) {
	cout << "Player's cards: " << endl;
	for (Card* card : human_cards) {
		cout << card->value << " " << card->suit << " " << card->charge << endl;
	}
	sleep(2);
	int player_choice;
	cout << "Select a card: ";
	cin >> player_choice;
	cout << human_cards[player_choice - 1] << endl;
	player_selected_card = human_cards[player_choice - 1];
	cout << player_selected_card << endl;
	cout << "You have selected the card: " << player_selected_card->value << " " << player_selected_card->suit << " " << player_selected_card->charge << endl;
	sleep(2);

}
bool isEvenRound(int round_number) {
	return round_number % 2 == 0;
}

void computer_select_cards(int round_number, Card*& computer_selected_card, vector<Card*>& computer_cards) {
	vector<Card*> possible_choices;
	cout << "Possible computer choices: " << endl;
	if (safe_cards(round_number, computer_cards)) {
		if (isEvenRound(round_number)) {
			for (int i = 0; i < computer_cards.size(); i++) {
				if (computer_cards[i]->value < 'D') {
					possible_choices.push_back(computer_cards[i]);
				};

			}
		}
		else {
			for (int i = 0; i < computer_cards.size(); i++) {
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
	else {
		int randNum = rand() % computer_cards.size();
		computer_selected_card = possible_choices[randNum];
		cout << "Computer chose the card: ";
		cout << computer_selected_card->value << " " << computer_selected_card->suit << " " << computer_selected_card->charge << endl;
		sleep(2);
	}


}

bool safe_cards(int round_number, vector<Card*>& computer_cards) {
	if (isEvenRound(round_number)) {
		for (int i = 0; i < computer_cards.size(); i++) {
			if (computer_cards[i]->value < 'E') {
				return true;
			}
		}
	}
	if (!isEvenRound(round_number)) {
		for (int i = 0; i < computer_cards.size(); i++) {
			if (computer_cards[i]->value > 'A') {
				return true;
			}
		}
	}
	return false;

}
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
void add_new_card(vector <Card*>& player_hand, vector<Card*>& flux_deck) {
	if (flux_deck.size() > 0) {
		player_hand.push_back(flux_deck[flux_deck.size() - 1]);
		flux_deck.erase(flux_deck.end() - 1);
	}
}
void triple_endl() {
	cout << endl;
	cout << endl;
	cout << endl;
}
void sleep(int value) {

	Sleep(value * 1000);

}