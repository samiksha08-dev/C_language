#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <dos.h>

#define WIDTH 40
#define HEIGHT 20

/* GLOBAL VARIABLES */
int basketX;
int eggX, eggY;
int score, lives, level, speed;
int eggType;   /* 0=normal, 1=golden, 2=bomb */

/* FUNCTION DECLARATIONS */
void border();
void showMenu();
void instructions();
void drawBasket();
void clearBasket();
void drawEgg();
void clearEgg();
void resetEgg();
void pauseGame();
void updateLevel();
void gameOver();
void gameLoop();

/* BORDER */
void border() {
    int i;
    for(i = 1; i <= WIDTH; i++) {
        gotoxy(i,1); printf("-");
        gotoxy(i,HEIGHT); printf("-");
    }
    for(i = 1; i <= HEIGHT; i++) {
        gotoxy(1,i); printf("|");
        gotoxy(WIDTH,i); printf("|");
    }
}

/* MENU */
void showMenu() {
    clrscr();
    gotoxy(12,6);  printf("EGG CATCHER GAME");
    gotoxy(10,8);  printf("1. Start Game");
    gotoxy(10,9);  printf("2. Instructions");
    gotoxy(10,10); printf("3. Exit");
}

/* INSTRUCTIONS */
void instructions() {
    clrscr();
    gotoxy(5,5);  printf("INSTRUCTIONS");
    gotoxy(5,7);  printf("A - Move Left");
    gotoxy(5,8);  printf("D - Move Right");
    gotoxy(5,9);  printf("P - Pause");
    gotoxy(5,10); printf("O  : Normal Egg (+1)");
    gotoxy(5,11); printf("@  : Golden Egg (+5)");
    gotoxy(5,12); printf("X  : Bomb Egg (-1 Life)");
    gotoxy(5,14); printf("Press any key to return");
    getch();
}

/* BASKET */
void drawBasket() {
    gotoxy(basketX, HEIGHT-1);
    printf("[===]");
}

void clearBasket() {
    gotoxy(basketX, HEIGHT-1);
    printf("     ");
}

/* EGG */
void drawEgg() {
    gotoxy(eggX, eggY);
    if(eggType == 0) printf("O");
    else if(eggType == 1) printf("@");
    else printf("X");
}

void clearEgg() {
    gotoxy(eggX, eggY);
    printf(" ");
}

/* RESET EGG */
void resetEgg() {
    int r;
    eggX = rand() % (WIDTH - 4) + 2;
    eggY = 2;

    r = rand() % 10;
    if(r < 6) eggType = 0;
    else if(r < 8) eggType = 1;
    else eggType = 2;
}

/* PAUSE */
void pauseGame() {
    gotoxy(14, HEIGHT/2);
    printf("GAME PAUSED");
    getch();
    gotoxy(14, HEIGHT/2);
    printf("           ");
}

/* LEVEL UPDATE */
void updateLevel() {
    if(score >= level * 10) {
        level++;
        if(speed > 60)
            speed -= 20;
        if(level % 3 == 0)
            lives++;   /* bonus life */
    }
}

/* GAME OVER */
void gameOver() {
    clrscr();
    gotoxy(15,10); printf("GAME OVER");
    gotoxy(13,12); printf("FINAL SCORE: %d", score);
    getch();
}

/* MAIN GAME LOOP (SMOOTH VERSION) */
void gameLoop() {
    char ch;

    score = 0;
    lives = 3;
    level = 1;
    speed = 200;
    basketX = 18;

    clrscr();
    border();
    resetEgg();

    while(lives > 0) {

        /* HUD */
        gotoxy(2, HEIGHT+1);
        printf("Score:%d Lives:%d Level:%d   ", score, lives, level);

        /* Draw objects */
        drawBasket();
        drawEgg();

        /* Input handling FIRST (smooth movement) */
        if(kbhit()) {
            ch = getch();
            clearBasket();

            if(ch == 'a' || ch == 'A') {
                if(basketX > 2)
                    basketX -= 2;   /* faster smooth move */
            }
            else if(ch == 'd' || ch == 'D') {
                if(basketX < WIDTH-6)
                    basketX += 2;
            }
            else if(ch == 'p' || ch == 'P') {
                pauseGame();
            }
            else if(ch == 27) { /* ESC */
                break;
            }
        }

        delay(speed);

        /* Move egg */
        clearEgg();
        eggY++;

        if(eggY == HEIGHT-1) {
            if(eggX >= basketX && eggX <= basketX+4) {
                if(eggType == 0) score++;
                else if(eggType == 1) score += 5;
                else lives--;
            } else {
                if(eggType != 2) lives--;
            }
            resetEgg();
        }

        updateLevel();
    }
    gameOver();
}

/* MAIN */
void main() {
    char choice;
    randomize();

    while(1) {
        showMenu();
        choice = getch();

        if(choice == '1')
            gameLoop();
        else if(choice == '2')
            instructions();
        else if(choice == '3')
            break;
    }
}
