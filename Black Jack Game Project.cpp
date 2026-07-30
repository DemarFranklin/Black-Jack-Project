#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

// Function template
// I used this to display stats neatly while also showing a reusable function.
template <typename T>
void printLabelValue(string label, T value)
{
    cout << label << value << endl;
}

// This class represents one playing card.
class Card
{
private:
    string face;
    string suit;
    int value;

public:
    Card()
    {
        face = "";
        suit = "";
        value = 0;
    }

    Card(string newFace, string newSuit, int newValue)
    {
        face = newFace;
        suit = newSuit;
        value = newValue;
    }

    string getFace()
    {
        return face;
    }

    string getSuit()
    {
        return suit;
    }

    int getValue()
    {
        return value;
    }

    void displayCard()
    {
        cout << face << " of " << suit;
    }
};

// This base class represents a participant in the game.
// Both Player and Dealer inherit from this class.
class Participant
{
protected:
    Card hand[12];
    int cardCount;

public:
    Participant()
    {
        cardCount = 0;
    }

    void clearHand()
    {
        cardCount = 0;
    }

    // Function overloading
    // This version adds one card object to the hand.
    void addCard(Card newCard)
    {
        if (cardCount < 12)
        {
            hand[cardCount] = newCard;
            cardCount++;
        }
    }

    // Function overloading
    // This version adds the same card multiple times if needed.
    void addCard(Card newCard, int times)
    {
        for (int i = 0; i < times; i++)
        {
            if (cardCount < 12)
            {
                hand[cardCount] = newCard;
                cardCount++;
            }
        }
    }

    int getCardCount()
    {
        return cardCount;
    }

    Card getCardAt(int index)
    {
        return hand[index];
    }

    // This calculates the total value of the hand.
    // Aces start as 11, then drop to 1 if the total goes over 21.
    int getTotal()
    {
        int total = 0;
        int aceCount = 0;

        for (int i = 0; i < cardCount; i++)
        {
            total += hand[i].getValue();

            if (hand[i].getFace() == "Ace")
            {
                aceCount++;
            }
        }

        while (total > 21 && aceCount > 0)
        {
            total -= 10;
            aceCount--;
        }

        return total;
    }

    bool isBust()
    {
        return getTotal() > 21;
    }

    bool hasBlackjack()
    {
        return cardCount == 2 && getTotal() == 21;
    }

    // Virtual function for polymorphism.
    virtual void showHand(bool hideFirstCard)
    {
        for (int i = 0; i < cardCount; i++)
        {
            if (i > 0)
            {
                cout << ", ";
            }

            if (hideFirstCard && i == 0)
            {
                cout << "[Hidden Card]";
            }
            else
            {
                hand[i].displayCard();
            }
        }

        cout << endl;
    }
};

// This class represents the player.
class Player : public Participant
{
public:
    void showHand(bool hideFirstCard) override
    {
        cout << "Player Hand: ";
        Participant::showHand(false);
        cout << "Player Total: " << getTotal() << endl;
    }
};

// This class represents the dealer.
class Dealer : public Participant
{
public:
    void showHand(bool hideFirstCard) override
    {
        cout << "Dealer Hand: ";
        Participant::showHand(hideFirstCard);

        if (!hideFirstCard)
        {
            cout << "Dealer Total: " << getTotal() << endl;
        }
    }

    bool shouldHit()
    {
        return getTotal() < 17;
    }
};

// This class manages the deck of cards.
class Deck
{
private:
    Card cards[52];
    int currentIndex;

public:
    Deck()
    {
        currentIndex = 0;
        buildDeck();
        shuffleDeck();
    }

    void buildDeck()
    {
        string suits[4] = {"Hearts", "Diamonds", "Clubs", "Spades"};
        string faces[13] = {"Ace", "2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King"};

        int index = 0;

        for (int s = 0; s < 4; s++)
        {
            for (int f = 0; f < 13; f++)
            {
                int value;

                if (faces[f] == "Ace")
                {
                    value = 11;
                }
                else if (faces[f] == "Jack" || faces[f] == "Queen" || faces[f] == "King")
                {
                    value = 10;
                }
                else
                {
                    value = f + 1;
                }

                cards[index] = Card(faces[f], suits[s], value);
                index++;
            }
        }

        currentIndex = 0;
    }

    void shuffleDeck()
    {
        for (int i = 0; i < 52; i++)
        {
            int randomIndex = rand() % 52;

            Card temp = cards[i];
            cards[i] = cards[randomIndex];
            cards[randomIndex] = temp;
        }

        currentIndex = 0;
    }

    Card dealCard()
    {
        if (currentIndex >= 52)
        {
            buildDeck();
            shuffleDeck();
        }

        Card dealtCard = cards[currentIndex];
        currentIndex++;

        return dealtCard;
    }
};

// This class controls the whole game.
class BlackjackGame
{
private:
    Deck deck;
    Player player;
    Dealer dealer;

    int wins;
    int losses;
    int ties;

public:
    BlackjackGame()
    {
        wins = 0;
        losses = 0;
        ties = 0;
    }

    // Pointer parameter
    // I used a pointer here so the function can work with either the player or dealer.
    void dealCardTo(Participant* participant)
    {
        Card dealtCard = deck.dealCard();
        participant->addCard(dealtCard);
    }

    // Function overloading
    // This version deals multiple cards using the same function name.
    void dealCardTo(Participant* participant, int amount)
    {
        for (int i = 0; i < amount; i++)
        {
            Card dealtCard = deck.dealCard();
            participant->addCard(dealtCard);
        }
    }

    void startRound()
    {
        player.clearHand();
        dealer.clearHand();

        deck.buildDeck();
        deck.shuffleDeck();

        dealCardTo(&player, 2);
        dealCardTo(&dealer, 2);
    }

    void showTableAtStart()
    {
        Participant* playerPtr = &player;
        Participant* dealerPtr = &dealer;

        cout << "\n-----------------------------\n";
        dealerPtr->showHand(true);
        cout << endl;
        playerPtr->showHand(false);
        cout << "-----------------------------\n";
    }

    void showTableAtEnd()
    {
        Participant* playerPtr = &player;
        Participant* dealerPtr = &dealer;

        cout << "\n-----------------------------\n";
        dealerPtr->showHand(false);
        cout << endl;
        playerPtr->showHand(false);
        cout << "-----------------------------\n";
    }

    void playerTurn()
    {
        int choice;

        while (!player.isBust())
        {
            cout << "\n1. Hit\n";
            cout << "2. Stand\n";
            cout << "Choice: ";
            cin >> choice;

            if (choice == 1)
            {
                dealCardTo(&player);

                cout << "\nPlayer draws a card.\n";
                player.showHand(false);

                if (player.isBust())
                {
                    cout << "Player busts.\n";
                    break;
                }
            }
            else if (choice == 2)
            {
                cout << "Player stands.\n";
                break;
            }
            else
            {
                cout << "Invalid choice.\n";
            }
        }
    }

    void dealerTurn()
    {
        cout << "\nDealer's turn.\n";

        while (dealer.shouldHit())
        {
            dealCardTo(&dealer);
            cout << "Dealer draws a card.\n";
        }
    }

    void determineWinner()
    {
        int playerTotal = player.getTotal();
        int dealerTotal = dealer.getTotal();

        showTableAtEnd();

        if (player.isBust())
        {
            cout << "Dealer wins.\n";
            losses++;
        }
        else if (dealer.isBust())
        {
            cout << "Dealer busts. Player wins.\n";
            wins++;
        }
        else if (playerTotal > dealerTotal)
        {
            cout << "Player wins.\n";
            wins++;
        }
        else if (dealerTotal > playerTotal)
        {
            cout << "Dealer wins.\n";
            losses++;
        }
        else
        {
            cout << "Tie game.\n";
            ties++;
        }
    }

    void showStats()
    {
        cout << "\nGame Statistics\n";
        printLabelValue("Wins: ", wins);
        printLabelValue("Losses: ", losses);
        printLabelValue("Ties: ", ties);
    }

    void play()
    {
        int menuChoice;
        char playAgain;

        do
        {
            cout << "\n===== Blackjack Menu =====\n";
            cout << "1. Play Blackjack\n";
            cout << "2. View Statistics\n";
            cout << "0. Exit\n";
            cout << "Choice: ";
            cin >> menuChoice;

            if (menuChoice == 1)
            {
                do
                {
                    startRound();
                    showTableAtStart();

                    if (player.hasBlackjack() && dealer.hasBlackjack())
                    {
                        showTableAtEnd();
                        cout << "Both have blackjack. Tie game.\n";
                        ties++;
                    }
                    else if (player.hasBlackjack())
                    {
                        showTableAtEnd();
                        cout << "Blackjack. Player wins.\n";
                        wins++;
                    }
                    else if (dealer.hasBlackjack())
                    {
                        showTableAtEnd();
                        cout << "Dealer has blackjack. Dealer wins.\n";
                        losses++;
                    }
                    else
                    {
                        playerTurn();

                        if (!player.isBust())
                        {
                            dealerTurn();
                        }

                        determineWinner();
                    }

                    cout << "\nPlay another round? (y/n): ";
                    cin >> playAgain;

                } while (playAgain == 'y' || playAgain == 'Y');
            }
            else if (menuChoice == 2)
            {
                showStats();
            }
            else if (menuChoice == 0)
            {
                cout << "Program ended.\n";
            }
            else
            {
                cout << "Invalid choice.\n";
            }

        } while (menuChoice != 0);
    }
};

int main()
{
    srand((unsigned)time(0));

    BlackjackGame game;
    game.play();

    return 0;
}