#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD 30
#define MAX_LEN 25
#define MAX_CHANCES 6

// Word banks: category Animals
const char *animals[3][MAX_WORD] = {
    // Easy
    {"cat","dog","cow","fox","bee","bat","pig","rat","owl","duck",
     "bear","wolf","hare","goat","frog","mole","deer","mule","elk","crow",
     "crab","eel","ant","yak","hen","fly","gnu","lark","toad","owl"
    },
    // Medium
    {"zebra","tiger","lion","otter","mouse","sheep","lizard","shark","camel",
     "koala","ferret","donkey","eagle","whale","shrew","sloth","raven","puma",
     "panda","skunk","puppy","octopus","pigeon","baboon","lemur","cobra","squid","falcon","raccoon","bison"
    },
    // Hard
    {"elephant","alligator","crocodile","orangutan","hedgehog","salamander","porcupine",
     "hummingbird","armadillo","chimpanzee","jackrabbit","kingfisher","mountaingoat",
     "butterfly","bullmastiff","spidermonkey","rattlesnake","antelope","grizzlybear","bluebottlefly",
     "porpoise","peacock","wallaby","nightingale","cheetah","honeyeater","bluewhale","horseshoecrab","raccoondog","mountainlion"
    }
};
//Words banks: category Countries
const char *countries[3][MAX_WORD] = {
    // Easy
    {"chad","togo","iraq","iran","cuba","mali","laos","fiji","oman","niue",
     "peru","qatar","spain","sudan","ghana","egypt","japan","india","kenya","italy",
     "uganda","ukraine","ireland","palau","rwanda","syria","tonga","yemen","libya","malta"
    },
    // Medium
    {"pakistan","algeria","bahamas","austria","belgium","jamaica","ecuador","argentina","finland",
     "germany","hungary","iceland","macau","lebanon","lesotho","liberia","myanmar","namibia","romania","turkey",
     "benin","guam","vanuatu","vietnam","sweden","panama","colombia","norway","poland","danmark"
    },
    // Hard
    {"bangladesh","australia","argentina","azerbaijan","capeverde","costarica","greenland","guatemala",
     "indonesia","lithuania","mauritius","nicaragua","singapore","venezuela","palestine","sanmarino","philippines","puertorico","luxembourg","madagascar",
     "martinique","micronesia","montenegro","mozambique","newzealand","turkishrep","northkorea","puertorico","uzbekistan","netherlands"
    }
};
//Words bank: category Food
const char *food[3][MAX_WORD] = {
    // Easy
    {"cake","fig","pea","bun","egg","meat","rice","tea","pie","jam",
     "ham","bun","plum","bread","toast","grape","salad","salsa","sandwich","juice",
     "pizza","pasta","steak","crepe","honey","pasta","sushi","sugar","wafer","chips"
    },
    // Medium
    {"avocado","spinach","burrito","spinach","coconut","popcorn","apricot","muffin","cereal","pepper",
     "papaya","muesli","celery","yogurt","cheese","pickle","walnut","pudding","banana","orange","almond",
     "sundae","pineapple","broccoli","eggplant","hotdog","lentils","pancake","caramel","fritter"
    },
    // Hard
    {"spaghetti","macaroni","cauliflower","fruitcake","cranberries","butterscotch","marshmallow","cantaloupe",
     "cheesecake","jellybeans","baklava","gingerbread","greenpepper","maplesyrup","russetapple","butterchicken",
     "sweetpotato","burdekinplum","parmesancheese","custardapple","cottagecheese","lemonade","gingerale","pomegranate",
     "shishkebab","pattypansquash","brusselssprouts","springrolls","eggfriedrice","manchurian"
    }
};
//Word Bank: category Random
const char *random_bank[3][MAX_WORD * 3];

void build_random_bank() {
    int d = 0;
    for (d = 0; d < 3; d++) {
        int j = 0,i = 0;
        for (i = 0; i < MAX_WORD; i++, j++){
            random_bank[d][j] = animals[d][i];
        }
        for (i = 0; i < MAX_WORD; i++, j++){ 
            random_bank[d][j] = countries[d][i];
        }
        for (i = 0; i < MAX_WORD; i++, j++){
            random_bank[d][j] = food[d][i];
        }
    }
}

// Function to pick word from chosen bank
const char* pick_word(const char **bank, int count) {
    return bank[rand()%count];
}
//Function to draw hangman
void draw_hangman(int mistakes) {
    printf("\n  _____\n  |   |\n  |   %c\n  |  %c%c%c\n  |  %c %c\n__|__\n\n",
    mistakes>0?'O':' ',
    mistakes>2?'/':' ',mistakes>1?'|':' ',mistakes>3?'\\':' ',
    mistakes>4?'/':' ',mistakes>5?'\\':' ' );
}
//Function to print the correct letter if guessed
void show_word(const char *w, const int *guessed) {
    int i;
    printf("Word: ");
    for (i=0; w[i]!='\0'; i++) {
        printf("%c ", guessed[i]?w[i]:'_'); 
    }
    printf("\n");
}
//Function to check if all the letters are guessed correctly or not
int all_guessed(const char *w, const int *guessed) {
    int i;
    for (i=0; w[i]!='\0'; i++) {
        if (!guessed[i]){ 
            return 0; 
        }
    }
return 1;
}
//Function to take the user input until the user enters a valid input
int choose_option(const char *prompt, int min, int max) {
    int n; 
    do {
        printf("%s",prompt); 
        scanf("%d",&n);
        while(getchar()!='\n'); 
    } while(n<min||n>max); 
    return n;
}
//Function to exit on pressing enter only
void wait_for_enter() {
    while(getchar()!='\n');
}
// Core single game round (classic mode)
int hangman_round(const char *word) {
    int len=strlen(word),g[MAX_LEN]={0},wrong=0; 
    char wrongs[MAX_CHANCES+1]="";
    while (wrong<MAX_CHANCES) {
        int i;
        draw_hangman(wrong); 
        show_word(word,g);
        printf("Misses: %s\n",wrongs);
        printf("Guess: "); 
        char c; 
        scanf(" %c",&c);
        int found=0;
        for(i=0;i<len;i++){
            if(word[i]==c && !g[i]){
               g[i]= 1;
               found=1;
            }
        }
        if(!found){
            wrongs[wrong++]=c,
            wrongs[wrong]='\0';
        }
        if(all_guessed(word,g)){
            show_word(word,g); 
            puts("You won!");
            wait_for_enter();
            return 1;
        }
    }
    draw_hangman(wrong);
    printf("Out of chances! The word was: %s\n",word);
    wait_for_enter();
    return 0;
}
//Function to connect Classic mode with hangman round
void classic_mode(const char *bank[], int count) {
    const char *word = pick_word(bank,count);
    hangman_round(word);
}
//Function to connect Time trial with hangman round
void time_trial(const char **bank, int count) {
    time_t start=time(0); 
    int score=0;
    while(time(0)-start<60) {
        const char *w=pick_word(bank,count);
        printf("[You have %ld seconds left]\n",60-(long)(time(0)-start));
        if(hangman_round(w)) 
        score++;
        else 
        break;
    }
    printf("Your time trial score: %d\n",score);
}
//Function to connect Nemesis Mode with Hangman Round
void nemesis_mode(const char **bank, int count) {
    int player=0,bot=0;
    while(player<6&&bot<6) {
        printf("Car progress: You [%d/6] | Bot [%d/6]\n",player,bot);
        const char *word=pick_word(bank,count);
        if(hangman_round(word)){ 
            player++;
        }
        else {
            bot++;
        }
    }
    if(player==6){
        puts("You win the word-race!");
    } 
    else {
        puts("Bot wins the race!");
    }
}

void game_menu() {
    build_random_bank();
    srand((unsigned int)time(0));
    puts("************Welcome to Hangman Refined************\n");
    puts("\nSelect Game Mode: \n1) Classic \n2) Time Trial \n3) Wordsmith Nemesis/Car Race\n");
    int mode = choose_option("> ",1,3);
    puts("\nSelect Words Category: \n1) Animals \n2) Countries \n3) Food \n4) Random Mix\n");
    int cat = choose_option("> ",1,4);
    puts("\nChoose Difficulty Level: \n1) Normal \n2) Medium \n3) Hard\n");
    int diff = choose_option("> ",1,3)-1;

    const char **bank;
    int wcount=MAX_WORD;
    if(cat==1) {
        bank=animals[diff];
    }
    else if(cat==2) {
        bank=countries[diff];
    }
    else if(cat==3) {
        bank=food[diff];
    }
    else {
        bank=random_bank[diff];
        wcount=MAX_WORD*3;
    }

    if(mode==1) {
        classic_mode(bank,wcount);
    }
    else if(mode==2) {
        time_trial(bank,wcount);
    }
    else {
        nemesis_mode(bank,wcount);
    }
}

int main() {
    char again;
    do {
        game_menu();
        printf("\nPlay again? (y/n): ");
        fflush(stdout); 
        scanf(" %c",&again);
        while(getchar()!='\n');
    } while(again=='y'||again=='Y');
    puts("Goodbye!");
    return 0;
}
