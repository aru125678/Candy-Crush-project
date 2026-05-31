#include <iostream>
#include <fstream>
#include <SFML/graphics.hpp>
#include <SFML/system.hpp>
#include <time.h>
#include <string>
using namespace sf;
using namespace std;

const int rows = 9;
const int col = 9;
int score = 0,target = 7500,moves =30;

RenderWindow window(VideoMode(1000, 1000), "Temp window", Style::Titlebar | Style::Close);

int randnum()
{
    //to return a random number/candy
    int x = rand() % 6 + 1; 

    return x;
}

int checkunique(int i,int j, int board[rows][col],int which,int type) {
   // which 1 = right | 2 = left | 3 = up | 4 = down
    int count = 0,index=0;
    bool check = true;

    while (type > 10) {
        type = type % 10;
    }

    if (type != 0) {
        if (which == 1) {
            index = 1;
            while ((j + index < col) && (check == true)) {
                if (board[i][j + index]%10 == type) {
                    count++;
                }
                else
                    check = false;
                index++;
            }
        }
        else  if (which == 2) {
            index = -1;
            while ((j + index > -1) && (check == true)) {
                if (board[i][j + index]%10 == type) {
                    count++;
                }
                else
                    check = false;
                index--;
            }
        }
        else  if (which == 3) {
            index = -1;
            while ((i + index > -1) && (check == true)) {
                if (board[i + index][j]%10 == type) {
                    count++;
                }
                else
                    check = false;
                index--;
            }
        }
        else  if (which == 4) {
            index = 1;
            while ((i + index < rows) && (check == true)) {
                if (board[i + index][j]%10 == type) {
                    count++;
                }
                else
                    check = false;
                index++;
            }
        }
    }

    return count;
}

void intialize(int (&board)[rows][col]) {
    // make the beggining board
    int val = 0;
    int up = 0, down = 0, right = 0, left = 0;
    for (int i = 0; i < rows; i++) {
       
        for (int j = 0; j < rows; j++) {
            board[i][j] = randnum();
        }
    }

   

    for (int i = 0; i < rows; i++) {

        for (int j = 0; j < rows; j++) {
            up = 0;
            down = 0;
            right = 0;
            left = 0;
            val = board[i][j];
            
            down = checkunique(i, j, board, 4, val);
            
            up =  checkunique(i, j, board, 3, val);
           
            left = checkunique(i, j, board, 2, val);
           
            right = checkunique(i, j, board, 1, val);
      
            if ((up > 1) || (down > 1) || (left > 1) || (right > 1)) {
                val = randnum();
                board[i][j] = val;
                j--;
            }
            
        }
    }


}

void popped(int(&board)[rows][col], int x, int y) {

    //check if special candy in group

    int index = 0,count =0, val = 0, special = 0,randx=0,randy=0;
    special = board[y][x] / 10;
    val = board[y][x] % 10;
    board[y][x] = 0;

    if (special == 0) {
        score = score + val * 10;
    }
    else if (special == 1) {
        score = score + 100;
        for (int i = 0; i < rows; i++) {
            popped(board, x, i);
        }
    }
    else if (special == 2) {
        score = score + 100;
        for (int i = 0; i < col; i++) {
            popped(board, i, y);
        }
    }
    else if (special == 3) {
        score = score + 250;

        for (int i = -1; i < 2; i++) {
            if ((i + y >= 0) && (i + y < rows)) {

                for (int j = -1; j < 2; j++) {
                    if ((j + x >= 0) && (j + x < col)) {
                        popped(board, j+x, i+y);
                    }
                }
            }
        }
        board[y][x] = 40 + val;
    }
    else if (special == 4) {
        //exploding candy can not be poped
        board[y][x] = 40 + val;
    }
    else if (special == 7) {
        //popping 10 random candies
        //count exists incase it loops forever
        score = score + 1000;
        while ((index<10)&&(count <100)) {
            randx = rand() % 8;
            randy = rand() % 8;

            if (board[randy][randx] != 0) {
                popped(board, randx, randy);
                index++;
            }
            count++;
        }


    }


}

bool checkpop(int x, int y, int(&board)[rows][col]) {
    int up = 0, down = 0, right = 0, left = 0, val = 0;
    bool swapped = true;


    up = 0;
    down = 0;
    right = 0;
    left = 0;
    val = board[y][x];

    if (val > 10) {
        val = val % 10;
    }

    down = checkunique(y, x, board, 4, val);

    up = checkunique(y, x, board, 3, val);

    left = checkunique(y, x, board, 2, val);

    right = checkunique(y, x, board, 1, val);

    if (up + down >= 4) {
        popped(board, x, y);
        board[y][x] = 77;
        popped(board, x, y+1);
        popped(board, x, y+2);
        popped(board, x, y-1);
        popped(board, x, y-2);
     
    }
    else if (right + left >= 4) {
        popped(board, x, y);
        board[y][x] = 77;
        popped(board, x+1, y);
        popped(board, x+2, y);
        popped(board, x-1, y);
        popped(board, x-2, y);
       
    }
    else if ((down == 2) && (right == 2)) {
        popped(board, x, y);
        board[y][x] = 30 + val;
        popped(board, x+1, y);
        popped(board, x+2, y);
        popped(board, x, y + 1);
        popped(board, x, y + 2);
        
    }
    else if ((down == 2) && (left == 2)) {
        

        popped(board, x, y);
        board[y][x] = 30 + val;
        popped(board, x - 1, y);
        popped(board, x - 2, y);
        popped(board, x, y + 1);
        popped(board, x, y + 2);
       
    }
    else if ((up == 2) && (right == 2)) {
       

        popped(board, x, y);
        board[y][x] = 30 + val;
        popped(board, x + 1, y);
        popped(board, x + 2, y);
        popped(board, x, y - 1);
        popped(board, x, y - 2);
    
    }
    else if ((up == 2) && (left == 2)) {
        

        popped(board, x, y);
        board[y][x] = 30 + val;
        popped(board, x - 1, y);
        popped(board, x - 2, y);
        popped(board, x, y - 1);
        popped(board, x, y - 2);
   
    }
    else if ((up == 2) && (down == 1)) {
        

        popped(board, x, y);
        board[y][x] = 10 + val;
       
        popped(board, x, y-1);
        popped(board, x, y-2);
        popped(board, x, y+1);
        
    }
    else if ((up == 1) && (down == 1)&&(left ==2 )) {


        popped(board, x, y);
        board[y][x] = 10 + val;

        popped(board, x, y - 1);
        popped(board, x, y + 1);
        popped(board, x-1, y);
        popped(board, x - 2, y);

    }
    else if ((up == 1) && (down == 1) && (right == 2)) {


        popped(board, x, y);
        board[y][x] = 10 + val;

        popped(board, x, y - 1);
        popped(board, x, y + 1);
        popped(board, x + 1, y);
        popped(board, x + 2, y);

    }
    else if ((right == 1) && (left == 1) && (up == 2)) {


        popped(board, x, y);
        board[y][x] = 10 + val;

        popped(board, x, y - 1);
        popped(board, x, y - 2);
        popped(board, x - 1, y);
        popped(board, x +1, y);

    }
    else if ((right == 1) && (left == 1) && (down == 2)) {


        popped(board, x, y);
        board[y][x] = 10 + val;

        popped(board, x, y + 1);
        popped(board, x, y + 2);
        popped(board, x - 1, y);
        popped(board, x + 1, y);

        }
    else if ((up == 1) && (down == 2)) {
        

        popped(board, x, y);
        board[y][x] = 10 + val;

        popped(board, x, y-1);
        popped(board, x, y+1);
        popped(board, x, y+2);
       
    }
    else if ((right == 2) && (left == 1)) {
       

        popped(board, x, y);
        board[y][x] = 20 + val;

        popped(board, x+1, y);
        popped(board, x+2, y);
        popped(board, x-1, y);
       
    }
    else if ((right == 1) && (left == 2)) {
        

        popped(board, x, y);
        board[y][x] = 20 + val;

        popped(board, x+1, y);
        popped(board, x-1, y);
        popped(board, x-2, y);
       
    }
    else if (up == 2) {
        popped(board, x, y);
        popped(board, x, y - 1);
        popped(board, x, y - 2);
        
    }
    else if ((up == 1) && (down == 1)) {
        popped(board, x, y);
        popped(board, x, y + 1);
        popped(board, x, y - 1);
       
    }
    else if (down == 2) {
        popped(board, x, y);
        popped(board, x, y + 1);
        popped(board, x, y + 2);
        
    }
    else if (right == 2) {
        popped(board, x, y);
        popped(board, x+1, y );
        popped(board, x+2, y );

    }
    else if ((right == 1)&&(left ==1)) {
        popped(board, x, y);
        popped(board, x + 1, y);
        popped(board, x -1, y);

    }
    else if (left == 2) {
        popped(board, x, y);
        popped(board, x-1, y);
        popped(board, x-2, y);
        
    }
    else
        swapped = false;


    return swapped;
}

bool blankswap(int(&board)[rows][col]) {
    //swapping for blanks make sure checkpop doesnt happen in motion
    //animation of swapping please insert
    bool swapped = false,nozero=true;
    for (int i = rows-1; i >0; i--) {
        for (int j = 0; j < col; j++) {
            nozero = true;
            if (board[i][j] == 0) {
                board[i][j] = board[i - 1][j];
                board[i - 1][j] = 0;//no need for temp we know its zero
                swapped = true;
                for (int k = i; k < rows; k++) {
                    if (board[k][j] == 0) {
                        nozero = false;
                    }
                }

                if (nozero == true) {
                    checkpop(j, i, board);
                }
            }
            
           
        }
    }

    return swapped;
}

bool swap(int x1,int y1,int x2,int y2,int (&board)[rows][col]) {
    int temp = 0,special1=0,special2=0,val =0;
    bool swap1 = false, swap2 = false;
    temp = board[y1][x1];
    board[y1][x1]= board[y2][x2];
    board[y2][x2] = temp;
    special1 = board[y1][x1] / 10;
    val = board[y1][x1] % 10;
    special2 = board[y2][x2] / 10;
    
    
    if (special1 > special2) {
        temp = special1;
        special1 = special2;
        special2 = temp;

        val= board[y2][x2] % 10;
       
    }

    if (((special1==1)&&(special2 ==1))|| ((special1 == 2) && (special2 == 1)) || ((special1 == 1) && (special2 == 2)) || ((special1 == 2) && (special2 == 2)) ) {
        score = score + 500;
        board[y1][x1] = 0;
        board[y2][x2] = 0;
        for (int i = 0; i < col; i++) {
            popped(board, i, y1);
        }
        
        for (int i = 0; i < rows; i++) {
            popped(board, x1, i);
        }
    }
    else if ( ((special1 == 1) && (special2 == 3)) || ((special1 == 2) && (special2 == 3)) || ((special1 == 3) && (special2 == 1)) || ((special1 == 3) && (special2 == 2)) ) {
        board[y1][x1] = 0;
        board[y2][x2] = 0;
        score = score + 1500;
        for (int i = -1; i < 2; i++) {
            if ((x1 + i >= 0)&&(x1+i<col)) {
                for (int j = 0; j < rows; j++) {
                    popped(board, x1+i, j);
                }
            }
        }
        for (int i = -1; i < 2; i++) {
            if ((y1 + i >= 0) && (y1 + i < rows)) {
                for (int j = 0; j < rows; j++) {
                    popped(board, j, y1+i);
                }
            }
        }
    }
    else if ((special1 ==3)&&(special2 ==3)) {
        for (int i = -2; i < 3; i++) {
            if ((i + y1 >= 0) && (i + y1 < rows)) {

                for (int j = -2; j < 3; j++) {
                    if ((j + x1 >= 0) && (j + x1 < col)) {
                        popped(board, j + x1, i + y1);
                    }
                }
            }
        }
    }
    else if ((special1 ==7)&&(special2 ==7)) {
        score = score + 2000;
        board[y1][x1] = 0;
        board[y2][x2] = 0;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < col; j++) {
                popped(board, j, i);
            }
        }
    }
    else if (special2 ==7) {
        score = score + 1000;
        board[y1][x1] = 0;
        board[y2][x2] = 0;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < col; j++) {
                if (board[i][j] %10 == val) {
                    board[i][j] = special1 * 10 + val;
                }
            }
        }
        //animatenthis
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < col; j++) {
                if (board[i][j] % 10 == val) {
                    popped(board,j,i);
                }
            }
        }
    }
    else {
        swap1 = checkpop(x1, y1, board);
        swap2 = checkpop(x2, y2, board);

        if ((swap1 == true) || (swap2 == true)) {
            
            
        }
        else {
            //to do:play invalid annimation
            //place them back
           
            temp = board[y1][x1];
            board[y1][x1] = board[y2][x2];
            board[y2][x2] = temp;
            moves++;
            return false;
        }
    }
    
    return true;
}

void emptycandy(int(&board)[rows][col]) {
    //if empty place candy
    //later if time code to not give 3 in a row

    for (int j = 0; j < col; j++) {
        if (board[0][j] == 0) {
            board[0][j] = randnum();
           
            
        }
    }

}

int userinput(int (&board)[rows][col],int x1,int y1,int x2,int y2) {
    //fancy sfml button or text box or mouse thing
    //succed =1 valid 0 invalid -1 means save and exit
    
    int succed =1;
    bool isfine = true,found =false,wait =true;
   
    
    if (!((x1 == x2 + 1) || (x1 == x2 - 1)||(x1 ==x2))) {
        isfine = false;
        succed = 0;
    }
    if (!((y1 == y2 + 1) || (y1 == y2 - 1)||(y1==y2))) {
        isfine = false;
        succed = 0;
    }
    if  ((y1 == y2)&&(x1==x2)) {
        isfine = false;
        succed = 0;
    }
   



    if (isfine == true) {
        swap(x1, y1, x2, y2, board);

    }
    
    return succed;
       

}

void display(int(&board)[rows][col]) {
    cout << "\n\n\n\n";
    
    

    for (int i = 0; i < rows; i++) {
        cout << endl;
        for (int j = 0; j < col; j++) {
            cout << board[i][j] << "  ";
        }
    }

}

bool checkexplode(int(&board)[rows][col]) {
    bool explosion = false;
    int val = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < col; j++) {
            val = board[i][j]/10;
            if (val ==4) {
                //
                board[i][j] = 0;
                explosion = true;
                for (int k = -1; k < 2; k++) {
                    if ((k + i >= 0) && (k + i < rows)) {

                        for (int l = -1; l < 2; l++) {
                            if ((l + j >= 0) && (l + j < col)) {
                                popped(board, j+l, i+k);
                            }
                        }
                    }
                }

            }
            
        }
    }
    return explosion;
}

bool possible(int(&board)[rows][col]) {
    bool foundswap = false,success=false;
    int tempscore = score,tempmoves =moves;
    int randx = 0, randy = 0,temp=0,up=0,down=0,left=0,right=0,val=0;
    int tempboard[rows][col];

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < rows; j++) {
            tempboard[i][j] = board[i][j];
        }
    }
    
    for (int i = 0; (i < rows)&&(foundswap == false); i++) {
        for (int j = 0; (j < col)&&(foundswap ==false); j++) {
            if (i > 0) {
                foundswap = swap(i, j, i, j - 1, board);
            }
            if ((i <rows-1)&&(foundswap ==false)) {
                foundswap = swap(i, j, i, j +1 , board);
            }
            if ((j < col - 1) && (foundswap == false)) {
                foundswap = swap(i, j, i+1, j, board);
            }
            if ((j >0) && (foundswap == false)) {
                foundswap = swap(i, j, i-1, j, board);
            }
        }
    }
    score = tempscore;
    moves = tempmoves;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < rows; j++) {
            board[i][j] = tempboard[i][j];
        }
    }

    if (foundswap == false) {
        while (success = false) {
            success = true;
            for (int i = 0; i < rows; i++) {
                for (int j = 0; j < rows; j++) {
                    randx = rand() % 8;
                    randy = rand() % 8;
                    temp = board[i][j];
                    board[i][j] = board[randy][randx];
                    board[randy][randx] = temp;
                }
            }

            for (int i = 0; i < rows; i++) {

                for (int j = 0; j < rows; j++) {
                    up = 0;
                    down = 0;
                    right = 0;
                    left = 0;
                    val = board[i][j];

                    down = checkunique(i, j, board, 4, val);

                    up = checkunique(i, j, board, 3, val);

                    left = checkunique(i, j, board, 2, val);

                    right = checkunique(i, j, board, 1, val);

                    if ((up > 1) || (down > 1) || (left > 1) || (right > 1)) {
                        success = false;
                        j--;
                    }

                }
            }
        }
    }


    return foundswap;
}

void settexture(int(&board)[rows][col],int y,int x, Texture &candy) {
    
    if (board[y][x] == 1) {
        candy.loadFromFile("Candy_Red.png");
    }
    else if (board[y][x] == 2) {
        candy.loadFromFile("Candy_Yellow.png");
    }
    else if (board[y][x] == 3) {
        candy.loadFromFile("Candy_Orange.png");
    }
    else if (board[y][x] == 4) {
        candy.loadFromFile("Candy_Blue.png");
    }
    else if (board[y][x] == 5) {
        candy.loadFromFile("Candy_Green.png");
    }
    else if (board[y][x] == 6) {
        candy.loadFromFile("Candy_Purple.png");
    }
    else if (board[y][x] == 0) {
        candy.loadFromFile("Blank.png");
    }//////////////////////////////////////////////////////////
    else if (board[y][x] == 11) {
        candy.loadFromFile("Candy_Red_VStripe.png");
    }
    else if (board[y][x] == 12) {
        candy.loadFromFile("Candy_Yellow_VStripe.png");
    }
    else if (board[y][x] == 13) {
        candy.loadFromFile("Candy_Orange_VStripe.png");
    }
    else if (board[y][x] == 14) {
        candy.loadFromFile("Candy_Blue_VStripe.png");
    }
    else if (board[y][x] == 15) {
        candy.loadFromFile("Candy_Green_VStripe.png");
    }
    else if (board[y][x] == 16) {
        candy.loadFromFile("Candy_Purple_VStripe.png");
    }/////////////////////////////////////////////////////////////////
    else if (board[y][x] == 21) {
        candy.loadFromFile("Candy_Red_HStripe.png");
    }
    else if (board[y][x] == 22) {
        candy.loadFromFile("Candy_Yellow_HStripe.png");
    }
    else if (board[y][x] == 23) {
        candy.loadFromFile("Candy_Orange_HStripe.png");
    }
    else if (board[y][x] == 24) {
        candy.loadFromFile("Candy_Blue_HStripe.png");
    }
    else if (board[y][x] == 25) {
        candy.loadFromFile("Candy_Green_HStripe.png");
    }
    else if (board[y][x] == 26) {
        candy.loadFromFile("Candy_Purple_HStripe.png");
    }//////////////////////////////////////////////////////////////
    else if (board[y][x] == 31) {
        candy.loadFromFile("Candy_Red_Wrap.png");
    }
    else if (board[y][x] == 32) {
        candy.loadFromFile("Candy_Yellow_Wrap.png");
    }
    else if (board[y][x] == 33) {
        candy.loadFromFile("Candy_Orange_Wrap.png");
    }
    else if (board[y][x] == 34) {
        candy.loadFromFile("Candy_Blue_Wrap.png");
    }
    else if (board[y][x] == 35) {
        candy.loadFromFile("Candy_Green_Wrap.png");
    }
    else if (board[y][x] == 36) {
        candy.loadFromFile("Candy_Purple_Wrap.png");
    }////////////////////////////////////////////////////////////
    else if (board[y][x] == 41) {
        candy.loadFromFile("Candy_Red_ex.png");
    }
    else if (board[y][x] == 42) {
        candy.loadFromFile("Candy_Yellow_ex.png");
    }
    else if (board[y][x] == 43) {
        candy.loadFromFile("Candy_Orange_ex.png");
    }
    else if (board[y][x] == 44) {
        candy.loadFromFile("Candy_Blue_ex.png");
    }
    else if (board[y][x] == 45) {
        candy.loadFromFile("Candy_Green_ex.png");
    }
    else if (board[y][x] == 46) {
        candy.loadFromFile("Candy_Purple_ex.png");
    }
    else if (board[y][x] == 77) {
        candy.loadFromFile("Candy_BOMB.png");
    }


}

void windowdisplay(int(&board)[rows][col],RectangleShape background, RectangleShape candy, RectangleShape backdrop,Text screentext,int gameid,bool once,int x, int y, RectangleShape select) {
    string line;
    string num;
    
    window.clear();
    window.draw(background);
    window.draw(backdrop);

    Texture candytext;
    screentext.setPosition(10, 10);
    line = "Score = " ;
    num = to_string(score);
    line = line + num;
    screentext.setString(line);
    window.draw(screentext);

    screentext.setPosition(10, 70);
    line = "Moves = ";
    num = to_string(moves);
    line = line + num;
    screentext.setString(line);
    window.draw(screentext);

    screentext.setPosition(10, 800);
    line = "Game ID = ";
    num = to_string(gameid);
    line = line + num;
    screentext.setString(line);
    window.draw(screentext);

    screentext.setPosition(10, 900);
    line = "Target = ";
    num = to_string(target);
    line = line + num;
    screentext.setString(line);
    window.draw(screentext);


    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < col; j++) {

            settexture(board, i, j, candytext);
            candy.setTexture(&candytext);
            candy.setPosition(j * 65.0f + 200, i * 65.0f + 200);
            window.draw(candy);

        }
    }
    if (once == true) {
        select.setPosition(x * 65 + 200, y * 65 + 200);
        window.draw(select);
    }


    window.display();
}

int main()
{
    const int rows = 9;
    const int col = 9;
    int board[rows][col];
    int tempboard[rows][col];
    int temp[20];
    int loadtype = 0,userin=0,gameid=0,length=0,tempscore=0,tempmoves=0,count=0;
    bool exit = false,explosion =true,wfile=true,first =true;
    string filename;

    int x1 = 0, x2 = 0, y1 = 0, y2 = 0;
    bool firstE = false,found =false,input =false,once =false;
    Vector2i mousepos;


    cout << "press 1 to load a previous game or any other key to start new game: ";
    cin >> loadtype;
    cin.clear();
    cin.ignore();
    
    
    srand(time(0));
    gameid = rand() % 999999 + 1;
    //unique code generated for game used in file handling

    if (loadtype == 1) {
        while (wfile == true) {
            wfile = false;
            cout << "\n\ninsert game id: ";
            cin >> gameid;
            filename = to_string(gameid);
            filename = filename + ".txt";
            ifstream game(filename);
            if (game.is_open()) {
                game >> score;
                game >> moves;

                for (int i = 0; i < rows; i++) {
                    for (int j = 0; j < rows; j++) {
                        game >> board[i][j];
                    }
                }

                game.close();
            }
            else {
                cout << "\n\nInvalid file try again";
                wfile = true;
            }

        }
    }
    else
        intialize(board);
    /////////////////////////////////////////////////////////
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < rows; j++) {
            tempboard[i][j] = board[i][j];
        }
    }



    RectangleShape background(Vector2f(1000.0f,1000.0f));
    RectangleShape candy(Vector2f(60.0f, 60.0f));
    RectangleShape backdrop(Vector2f(70.0f*(col), 70.0f * (rows)));
    RectangleShape select(Vector2f(65.0f, 65.0f));
    Font Ariel;
    Text score_txt;

    Ariel.loadFromFile("Candy_Crush.ttf");
    score_txt.setFont(Ariel);
    score_txt.setPosition(10, 10);
    score_txt.setFillColor(Color::Black);
    score_txt.setCharacterSize(60);
    score_txt.setStyle(sf::Text::Bold);

    
    backdrop.setPosition( 175,175);
    backdrop.setFillColor(Color(255,255,255,128));
    select.setFillColor(Color(255, 215, 0, 128));

    Texture backgroundtext;
    Texture candytext;
  

    backgroundtext.loadFromFile("background.jpg");
    background.setTexture(&backgroundtext);

    

    candytext.loadFromFile("Candy_Green.png");
    candy.setTexture(&candytext);//to avoid cutting error


    while ((window.isOpen())&&(moves >0)) {
       
        
        
        

        
        windowdisplay(board, background, candy, backdrop, score_txt, gameid,firstE,x1,y1,select);
        
        userin = 0;
        input = false;
        found = false;
        Event evnt;
        

        while (window.pollEvent(evnt)) {
            
                if (evnt.type == evnt.Closed) {
                    filename = to_string(gameid);
                    filename = filename + ".txt";
                    ofstream game(filename);
                    if (game.is_open()) {
                        game << to_string(score)+"\n";
                        game << to_string(moves)+"\n";

                        for (int i = 0; i < rows; i++) {
                            for (int j = 0; j < rows; j++) {
                                game << to_string(board[i][j])+"\n";
                            }
                        }

                        game.close();
                    }
                    window.close();
                }
                else if (evnt.type == evnt.MouseButtonPressed) {
                    input = true;
                }

                if ((input ==true) && (firstE == false)) {
                    
                    

                    if (Mouse::Button::Left == evnt.mouseButton.button) {
                        mousepos.x = evnt.mouseButton.x;
                        mousepos.y = evnt.mouseButton.y;
                    }

                    if (((float)mousepos.x < 200) || ((float)mousepos.x > 780) || ((float)mousepos.y < 200) || (float)mousepos.y > 780) {


                    }
                    else {
                        
                        for (int i = 0; (i < rows) && (found == false); i++) {
                            if (mousepos.y <= 200 + (i+1) * 65) {
                                for (int j = 0; (j < col) && (found == false); j++) {
                                    if (mousepos.x <= 200 + (j+1) * 65) {
                                        found = true;
                                        x1 = j;
                                        y1 = i;
                                        
                                        firstE = true;
                                    }


                                }
                            }
                        }
                    }

                    
                }
                else if ((input ==true) && (firstE == true)) {
                    

                    if (Mouse::Button::Left == evnt.mouseButton.button) {
                        mousepos.x = evnt.mouseButton.x;
                        mousepos.y = evnt.mouseButton.y;
                    }

                    if (((float)mousepos.x < 200) || ((float)mousepos.x > 780) || ((float)mousepos.y < 200) || (float)mousepos.y > 780) {


                    }
                    else {
                        
                        for (int i = 0; (i < rows) && (found == false); i++) {
                            if (mousepos.y <= 200 + (i+1) * 65) {
                                for (int j = 0; (j < col) && (found == false); j++) {
                                    if (mousepos.x <= 200 + (j+1) * 65) {
                                        found = true;
                                        x2 = j;
                                        y2 = i;
                                        
                                        firstE = false;
                                        userin = userinput(board, x1, y1, x2, y2);
                                        
                                        
                                    }


                                }
                            }
                        }
                    }

                    
                }
            
            
        }



        
        if ((userin==1)) {

            
            explosion = true;
            windowdisplay(board, background, candy, backdrop, score_txt, gameid, firstE, x1, y1, select);


            if (userin == 1) {

                while (explosion == true) {

                    sleep(seconds(0.5f));
                    emptycandy(board);
                    windowdisplay(board, background, candy, backdrop, score_txt, gameid,firstE, x1, y1, select);
                    sleep(seconds(0.5f));

                    while (blankswap(board)) {
                        for (int j = 0; j < col; j++) {
                            checkpop(j, 0, board);
                        }
                        emptycandy(board);
                        
                        windowdisplay(board, background, candy, backdrop, score_txt, gameid, firstE, x1, y1, select);
                        sleep(seconds(0.5f));
                    }
                    ////////////////////////////////////////////////////////////////////////////////////////////
                    for (int j = 0; j < col; j++) {
                        while (checkpop(j, 0, board)) {
                            sleep(seconds(0.5f));
                            emptycandy(board);
                            windowdisplay(board, background, candy, backdrop, score_txt, gameid, firstE, x1, y1, select);
                            sleep(seconds(0.5f));

                            while (blankswap(board)) {
                                for (int j = 0; j < col; j++) {
                                    checkpop(j, 0, board);
                                }
                                emptycandy(board);

                                windowdisplay(board, background, candy, backdrop, score_txt, gameid, firstE, x1, y1, select);
                                sleep(seconds(0.5f));
                            }
                            j = 0;
                        }
                    }
                    sleep(seconds(0.5f));
                    explosion = checkexplode(board);
                    windowdisplay(board, background, candy, backdrop, score_txt, gameid, firstE, x1, y1, select);

                }
                moves--;
            }
            ////////////////////////////////////////////

            windowdisplay(board, background, candy, backdrop, score_txt, gameid, firstE, x1, y1, select);
        }
    }
   
   
    
    return 0;
}

