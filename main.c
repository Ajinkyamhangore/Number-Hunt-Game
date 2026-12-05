
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    int choice, difficulty, maxNumber, maxAttempts;
    int secret, guess, attempts, distance, won, score;
    int gamesPlayed = 0, gamesWon = 0, gamesLost = 0;
    int totalScore = 0, highScore = 0;
    int status, ch;

    srand(time(0));

    while (1)
    {
        printf("\n================================\n");
        printf("          NUMBER HUNT\n");
        printf("================================\n");
        printf("1. Play Game\n");
        printf("2. Instructions\n");
        printf("3. Player Statistics\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        status = scanf("%d", &choice);

        if (status == EOF)
            return 0;

        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }

        if (status != 1)
        {
            printf("Please enter a number.\n");
            continue;
        }

        switch (choice)
        {
            // Start the game
            case 1:

                printf("\n--- SELECT DIFFICULTY ---\n");
                printf("1. Easy   (1-50, 10 attempts)\n");
                printf("2. Medium (1-100, 7 attempts)\n");
                printf("3. Hard   (1-200, 5 attempts)\n");
                printf("Enter difficulty: ");

                status = scanf("%d", &difficulty);

                if (status == EOF)
                    return 0;

                while ((ch = getchar()) != '\n' && ch != EOF)
                {
                }

                if (status != 1 || difficulty < 1 || difficulty > 3)
                {
                    printf("Invalid difficulty.\n");
                    break;
                }

                // Set difficulty level
                switch (difficulty)
                {
                    case 1:
                        maxNumber = 50;
                        maxAttempts = 10;
                        break;

                    case 2:
                        maxNumber = 100;
                        maxAttempts = 7;
                        break;

                    case 3:
                        maxNumber = 200;
                        maxAttempts = 5;
                        break;
                }

                // Generate random number
                secret = (rand() % maxNumber) + 1;

                attempts = 0;
                won = 0;
                score = 0;

                printf("\nI have selected a number between 1 and %d.\n", maxNumber);
                printf("You have %d attempts!\n", maxAttempts);

                // Start guessing
                do
                {
                    printf("\nAttempt %d/%d\n", attempts + 1, maxAttempts);
                    printf("Enter your guess: ");

                    status = scanf("%d", &guess);

                    if (status == EOF)
                        return 0;

                    while ((ch = getchar()) != '\n' && ch != EOF)
                    {
                    }

                    // Validate input
                    if (status != 1 || guess < 1 || guess > maxNumber)
                    {
                        printf("Enter a valid number from 1 to %d.\n", maxNumber);
                        continue;
                    }

                    attempts++;

                    // Check correct answer
                    if (guess == secret)
                    {
                        won = 1;

                        score = (maxAttempts - attempts + 1)
                                * 10 * difficulty;

                        printf("\nYOU WIN! The secret number was %d.\n", secret);
                        printf("Attempts used: %d\n", attempts);
                        printf("Points earned: %d\n", score);

                        break;
                    }

                    // Higher or lower hint
                    if (guess > secret)
                    {
                        printf("Hint: Guess a lower number.\n");
                    }
                    else
                    {
                        printf("Hint: Guess a higher number.\n");
                    }

                    // Calculate distance from secret number
                    distance = abs(secret - guess);

                    if (distance <= 5)
                    {
                        printf("Very close!\n");
                    }
                    else if (distance <= 10)
                    {
                        printf("You are getting close!\n");
                    }
                    else
                    {
                        printf("You are far away!\n");
                    }

                    printf("Attempts remaining: %d\n",
                           maxAttempts - attempts);

                } while (attempts < maxAttempts);

                // Update game statistics
                gamesPlayed++;

                if (won == 1)
                {
                    gamesWon++;
                    totalScore += score;

                    if (score > highScore)
                    {
                        highScore = score;
                        printf("New high score!\n");
                    }
                }
                else
                {
                    gamesLost++;

                    printf("\nGAME OVER! The secret number was %d.\n", secret);
                    printf("Points earned: 0\n");
                }

                printf("Returning to main menu. Select 1 to play again.\n");

                break;

            // Display instructions
            case 2:

                printf("\n--- HOW TO PLAY ---\n");
                printf("1. Select a difficulty level.\n");
                printf("2. Guess the secret number before attempts run out.\n");
                printf("3. Use the higher/lower and distance hints.\n");
                printf("4. Fewer attempts and higher difficulty multipliers earn more points.\n");
                printf("5. Invalid inputs do not cost an attempt.\n");

                break;

            // Display player statistics
            case 3:

                printf("\n--- PLAYER STATISTICS ---\n");
                printf("Games played : %d\n", gamesPlayed);
                printf("Games won    : %d\n", gamesWon);
                printf("Games lost   : %d\n", gamesLost);
                printf("Total score  : %d\n", totalScore);
                printf("High score   : %d\n", highScore);

                if (gamesPlayed > 0)
                {
                    printf("Win rate     : %.2f%%\n",
                           gamesWon * 100.0 / gamesPlayed);
                }
                else
                {
                    printf("Win rate     : 0.00%%\n");
                }

                break;

            // Exit game
            case 4:

                printf("\nThank you for playing NUMBER HUNT!\n");

                return 0;

            // Invalid menu choice
            default:

                printf("Invalid choice. Select 1 to 4.\n");
        }
    }

    return 0;
}
