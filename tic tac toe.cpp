
#include <stdio.h>

// Function Declarations
void initializeboard(char board[3][3]);
void displayboard(char board[3][3]);
int checkwinner(char board[3][3], char player);
int checkdraw(char board[3][3]);
void clearinputbuffer();
void playgame();

int main()
{
    char again;

    printf("================================\n");
    printf("         TIC-TAC-TOE GAME\n");
    printf("================================\n");

    do
    {
        playgame();

        printf("\nDo You Want To Play Again(Y/N): \n");
        scanf("%c", &again);
        clearinputbuffer();

    } while(again == 'Y' || again == 'y');

    printf("\nThank You For Playing.\n");

    return 0;
}

// Initialize The Board
void initializeboard(char board[3][3])
{
    char num = '1';

    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            board[i][j] = num++;
        }
    }
}

// Display Board
void displayboard(char board[3][3])
{
    printf("\n");

    for(int i = 0; i < 3; i++)
    {
        printf(" ");

        for(int j = 0; j < 3; j++)
        {
            printf(" %c ", board[i][j]);

            if(j < 2)
                printf("|");
        }

        printf("\n");

        if(i < 2)
            printf("----+---+----\n");
    }

    printf("\n");
}

// Check whether a player has won
int checkwinner(char board[3][3], char player)
{
    // Check Row
    for(int i = 0; i < 3; i++)
    {
        if(board[i][0] == player &&
           board[i][1] == player &&
           board[i][2] == player)
        {
            return 1;
        }
    }

    // Check Columns
    for(int j = 0; j < 3; j++)
    {
        if(board[0][j] == player &&
           board[1][j] == player &&
           board[2][j] == player)
        {
            return 1;
        }
    }

    // Diagonals
    if(board[0][0] == player &&
       board[1][1] == player &&
       board[2][2] == player)
    {
        return 1;
    }

    if(board[0][2] == player &&
       board[1][1] == player &&
       board[2][0] == player)
    {
        return 1;
    }

    return 0;
}

// Check whether the game is a draw
int checkdraw(char board[3][3])
{
    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            if(board[i][j] >= '1' &&
               board[i][j] <= '9')
            {
                return 0;
            }
        }
    }

    return 1;
}

// Clear invalid or leftover input
void clearinputbuffer()
{
    int ch;

    while((ch = getchar()) != '\n' && ch != EOF)
    {
        // Clear input
    }
}

// Main game function
void playgame()
{
    char board[3][3];
    char currentplayer = 'X';
    int positions, row, column;

    initializeboard(board);

    printf("\nPlayer 1 = X\n");
    printf("Player 2 = O\n");

    while(1)
    {
        displayboard(board);

        printf("Player %c Enter Positions(1-9): ", currentplayer);

        if(scanf("%d", &positions) != 1)
        {
            printf("Invalid input!\n Enter a number.\n");
            clearinputbuffer();
            continue;
        }

        clearinputbuffer();

        // Check valid position
        if(positions < 1 || positions > 9)
        {
            printf("Invalid position!\n Choose 1 to 9.\n");
            continue;
        }

        // Convert position into row and column
        row = (positions - 1) / 3;
        column = (positions - 1) % 3;

        // Check whether position is already occupied
        if(board[row][column] == 'X' ||
           board[row][column] == 'O')
        {
            printf("Position already occupied! Try again.\n");
            continue;
        }

        // Place player's symbol
        board[row][column] = currentplayer;

        // Check winner
        if(checkwinner(board, currentplayer))
        {
            displayboard(board);
            printf("Congratulations! Player %c wins!\n", currentplayer);
            break;
        }

        // Check draw
        if(checkdraw(board))
        {
            displayboard(board);
            printf("Game Over! Match Draw.\n");
            break;
        }

        // Switch player
        if(currentplayer == 'X')
        {
            currentplayer = 'O';
        }
        else
        {
            currentplayer = 'X';
        }
    }
}

