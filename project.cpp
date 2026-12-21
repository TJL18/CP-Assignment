#include <iostream>
#include <string>
#include <cctype>
#include <chrono>
#include <thread>
#include <cstdlib>
using namespace std;

//Global variables declaration
const int q_size = 3;
int score = 0, hp = 5, correct_count =0;

//Arrays declaration
const string type_name[3] = {"Animal","Object","Nature"};   //Riddle Type Array
const string diff_name[3] = {"Easy","Medium","Hard"};   //Riddle Difficulty Levels Array

const string question[3][3][q_size] = {
    {//Animal
        {// Easy
            "I have a long neck and eat leaves from tall trees. What am I?",
            "I have long ears, love to hop around and eat carrots. What am I?",
            "I swing from tree to tree using my tail and arms. What am I?"
        },
        {//Medium
            "The English alphabet goes from A to Z but my name goes from Z to A. What am I?",
            "I have colorful wings and dance from flower to flower in the garden. What am I?",
            "My nose is long like a hose, my ears are big like fans, and I stomp loudly when I walk. What am I?"
        },
        {//Hard
            "I jumps when I walk and sit when stands. What am I?",
            "I hide my treasure in the tree hollows, my tail is big and fluffy. What am I?",
            "I live at the freezing south, have wings I cannot fly with, and swim beneath the ice. What am I?"
        }
    },
    {//Object
        {// Easy
            "I have a tail and a head, but no body. What am I?",
            "I start as a tree but end as something you write on. What am I?",
            "I am round and bouncy! Bounce me with your hands or kick me with your feet. What am I?"
        },
        {//Medium
            "I have cities but no houses, mountains but no trees, water but no fish. What am I?",
            "I have two hands, a round face that spins all day, but I never move from spot. What am I?",
            "Blow me up and I grow big and round! What am I?"
        },
        {//Hard
            "I go up and down, but never move. What am I?",
            "I have a neck without head, two arms without hands, and a body you can slip right into. What am I?",
            "The more I eat, the smaller I get. What am I?"
        }
    },
    {//Nature
        {// Easy
            "I fall down but never get hurt and the ground is wet. What am I?",
            "I rise in the morning and shine bright all day. What am I?",
            "After rain, I bend across the sky as bridge but nobody can climb. What am I?"
        },
        {//Medium
            "I have no wings, but I can fly. I have no eyes, but I can cry. What am I?",
            "I breathe in what you breathe out, and grow taller every year. What am I?",
            "I come out at night. Sometimes I look like a curved boat, and sometimes like a round plate. What am I?"
        },
        {//Hard
            "I grow when i eat, but die when I drink. What am I?",
            "You cannot see me and I always touch you. What am I?",
            "I follow you everywhere in the sunshine, but I hide when it gets dark. What am I?"
        }
    }
                                        };
const string answer[3][3][q_size] = {
                                        {
                                           {"giraffe","rabbit","monkey"},
                                           {"zebra","butterfly","elephant"},
                                           {"kangaroo","squirrel","penguin"}
                                        },
                                        {
                                            {"coin","paper","ball"},
                                            {"map","clock","balloon"},
                                            {"staircase","clothes","eraser"}
                                        },
                                        {
                                            {"rain","sun","rainbow"},
                                            {"cloud","tree","moon"},
                                            {"fire","air","shadow"}
                                        }
                                    };
const string hint[3][3][q_size] = {
                                    {//Animal
                                        {//Easy
                                            "I am the tallest animal at zoo!",
                                            "I am famous for delivering Easter eggs.",
                                            "I love bananas and make cheeky faces."
                                        },
                                        {//Medium
                                            "I look like a horse in black and white pajamas.",
                                            "I used to be a fuzzy caterpillar.",
                                            "I am the biggest animal on land."
                                        },
                                        {//Hard
                                            "I have a pocket and loves to hop.",
                                            "I am a super fast tree climber.",
                                            "I am a chubby black-and-white animal."
                                        }
                                    },
                                    {//Object
                                        {//Easy
                                            "I make a clink-clink sound when shaken.",
                                            "Books are made of many sheets of me.",
                                            "I have no front and no back, looks the same no matter how I roll."
                                        },
                                        {//Medium
                                            "I am a drawing that helps you not get lost.",
                                            "I hang on the wall or sit on your nightstand to tell you time.",
                                            "You see lots of me at birthday parties."
                                        },
                                        {//Hard
                                            "You use me to get from one floor to another.",
                                            "I stay the same size so you need bigger ones as you grow taller.",
                                            "I live inside a pencil case."
                                        }
                                    },
                                    {//Nature
                                        {//Easy
                                            "You need an umbrella when I fall down!",
                                            "Sunflowers always turn to face me.",
                                            "I have seven bright colors."
                                        },
                                        {//Medium
                                            "I like cotton candy in the sky.",
                                            "Squirrels build nests in my branches.",
                                            "I hang in the dark night sky."
                                        },
                                        {//Hard
                                            "I am hot and bright red. Don't touch me!",
                                            "I fill up balloons and tires.",
                                            "A dark copy of you on the ground"
                                        }
                                    }
                                };


string player_ans[q_size];      //Array storing player answers

//function declaration
void home();         // Homepage header : displays the welcome message and the player's current total score
int check_choice(string prompt);        //show user prompt and read user choice, repeats until the input is valid
void countdown();        //Countdown before game start
void transform_ans(string& ans);        //Convert player answer into lowerspaces and remove spaces
int ask_question(int type, int diff);       //Asks questions, gives hint, deducts HP, calculate scores for each round
void print_worksheet(int type,int diff, int earn_score);        //Prints game review and summary of performance
char ask_option();      //Ask whether player wants to play again or end the game

//Main function
int main()
{
    char opt;

    do
    {
        home();

        cout << "--------------------------------------------";
        cout << "\nPlease choose the type of riddle game\n";
        for (int i=0; i<3; i++)
        {
            cout << i+1 << ". " << type_name[i] << endl;
        }
        int type = check_choice("\nType (1/2/3) :  ") - 1;

        cout << "\n--------------------------------------------";
        cout << "\nPlease choose the difficulty of riddle game\n";
        for (int i=0; i<3; i++)
        {
            cout << i+1 << ". " << diff_name[i] << endl;
        }
        int diff = check_choice("\nDifficulty (1/2/3) : ") - 1;

        countdown();

        system("cls");

        int earn_score = ask_question(type,diff);

        system("cls");

        print_worksheet(type,diff, earn_score);

        opt = ask_option();

        if (opt == 'y' || opt == 'Y')
            {
                system("cls");
                hp = 5;
                correct_count = 0;
                for (int i=0; i<q_size; i++)
                    player_ans[i]="";
            }
        else{
            cout << "\n\nYour score: " << score << "p" << endl;
            cout << "Thank you! See you next time. :)" << endl;
            break;
        }
    }
    while (opt == 'y' || opt == 'Y');

}


//function definition
void home()
{
    cout << "Hello! Welcome to the Riddle Game!" << endl;
    cout << "===================================" << endl;
    cout << "Your current score: " << score << "p" << endl << endl;

}

int check_choice(string prompt)
{
    int choice;
    cout << prompt;
    cin >> choice;

    while(!cin >> choice || choice > 3 || choice < 1)
    {
        cin.clear();
        cin.ignore(10000,'\n');
        cout << "\nInvalid input, try again." << endl;
        cout << prompt;
        cin >> choice;
    }
    cin.ignore(10000, '\n');
    return choice;
}

void countdown()
{

    for (int i=5; i>=1; i--)
    {
        system("cls");
        cout << "Are you ready? The riddle games will start soon.\n\n";
        cout  << "\n\n\n\t\t\t" << i << endl;
        this_thread::sleep_for(chrono::seconds(1));
    }
    system("cls");
    cout  << "\n\n\n\t\t\tGo!" << endl;
    this_thread::sleep_for(chrono::milliseconds(600));
}

void transform_ans(string& ans)
{
    ans.erase(0, ans.find_first_not_of(' '));
    ans.erase(ans.find_last_not_of(' ') + 1);

    for (int i=0; i<ans.length(); i++){
        ans[i] = tolower(ans[i]);
    }
}

int ask_question(int type, int diff)
{
    int earn_score = 0;
    cout << "-----------------------  "  << type_name[type] << " - " << diff_name[diff] << "  -----------------------" << endl;
        cout << "There are " << q_size << " questions for this section. Answer the questions. "<<endl;
        cout << "Think carefully before you answer, you only have 5 HP. Good Luck!" << endl << endl;

    for (int i=0; i<q_size; i++)
    {
        cout << "================================================================" << endl;
        cout << "Current HP: " << hp << "\tScore: " << score  << "p"<< endl << "-------------------------"<< endl;
        cout << "Q" << i+1 << ": " << question[type][diff][i] << endl;
        cout << " A: ";
        getline (cin, player_ans[i]);
        transform_ans(player_ans[i]);

        while (player_ans[i] != answer[type][diff][i])
        {
            hp = hp -1;
            score = score - 5;
            earn_score -= 5;
            if (hp == 0)
            {
                return earn_score;
            }
            cout << "\nWrong, let's try again." << endl;
            cout << "Hint: " <<hint[type][diff][i] << endl << endl;


            cout << "\nCurrent HP: " << hp << "\tScore: " << score  << "p" << endl << "-------------------------"<< endl;
            cout << "Q" << i+1 << ": " << question[type][diff][i] << endl;
            cout << " A: ";
            getline (cin, player_ans[i]);
            transform_ans(player_ans[i]);
        }
        cout << "\nGood! That's right!\n\n";
        correct_count ++;
        if (diff == 0){
            score = score + 10;
            earn_score +=10;
            cout << "   + 10p !   \n\n";
            }
        else if (diff == 1){
            score = score + 20;
            earn_score +=20;
            cout << "   + 20p !!   \n\n";
            }
        else{
            score = score + 30;
            earn_score +=30;
            cout << "   + 30p !!!   \n\n";
            }
    }
return earn_score;
}

void print_worksheet(int type,int diff, int earn_score)
{   if (hp==0){
    cout << "Oops! Game over. You ran out of HP..." << endl;
}
    else{
    cout << "\nCongratulations! You finished all the riddles of this section!" << endl;
    cout << "You earned " << earn_score << "p in this section!" << endl;
    }
    cout << "=====================================================================================================" << endl;
    cout << "\t\t\t\t     " << type_name[type] << " - " << diff_name[diff] << endl;
    cout << "=====================================================================================================" << endl;

    cout << "Remaining HP: " << hp;
    cout << "\t\t\tYour Achievement:" << correct_count << "/" << q_size;
    cout << "\t\tCurrent Score: " << score << "p"<< endl;

    if (hp == 5 && correct_count == 3)
    {
        cout << "\nRank: S (Riddle Master) - Unbelievable!!! You got 100% correct for all questions on your first try! " << endl;
    }
     else if (hp >= 3 && correct_count == 3)
        cout << "\nRank: A (Elite) - Superb! Your achievement is amazing!!\n";
    else if (hp > 0 && correct_count == 3)
        cout << "\nRank: B (Intermediate) - Excellent! You survived and solved all the riddles!\n";
    else if (hp == 0 && correct_count == 2)
        cout << "\nRank: C (Novice) - Great job! You have a good try.\n";
    else if (hp == 0 && correct_count == 1)
        cout << "\nRank: D (Beginner) - Well done! Every step is a new discovery. Keep up your effort.\n";
    else
        cout << "\nRank: F (Out of Lives) - Don't give up. Failure is the mother of success. Try again!\n";

    cout << endl << "=====================================================================================================" << endl;
    cout << "\t\t\t\t\tQuestion                         " << endl;
    cout << "=====================================================================================================";
    for (int i=0; i<q_size; i++)
    {
        cout << endl << "Q" << i+1 << ". " <<question[type][diff][i] << endl;
        if (player_ans[i] != answer[type][diff][i])
        {
            cout << "Your last answer: " << player_ans[i] << " X" << endl;
            cout << "Correct Answer: "<< answer[type][diff][i] << endl << endl;
        }
        else
            cout << "Your answer: " << player_ans[i]   << "  (Correct)" << endl;
    }
    cout << "=====================================================================================================";
}

char ask_option()
{
    char opt;

    cout << "\n\nDo you want to try again(Y/N): ";
    cin >> opt;

    while(!cin >> opt || (opt != 'y' && opt != 'Y' && opt != 'n' && opt != 'N'))
    {
        cin.clear();
        cin.ignore(10000,'\n');
        cout << "\nInvalid input, try again." << endl;
        cout << "Do you want to try again(Y/N): ";
        cin >> opt;
    }
    cin.ignore(10000, '\n');
    return opt;
}


