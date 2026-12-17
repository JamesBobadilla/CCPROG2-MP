/**
* Description : <short description of the project>
* Author/s : Bobadilla, James Ron G.
* Culili, John Lenard M.
* Section : S14/S20
* Last Modified : 3/28/26
* Acknowledgments : <
* https://solarianprogrammer.com/2019/04/08/c-programming-ansi-escape-codes-windows-macos-linux-terminals/ (how to add colors to text) 
* https://codes.com/tutorial/andy/ansi-colors (list of ANSI color codes)
* https://stackoverflow.com/questions/7898215/how-can-i-clear-an-input-buffer-in-c#:~:text=use%20fflush(),flush (clearing program buffers)>
*/

/**
* This is to certify that this project is my/our own work, based on my/our personal
* efforts in studying and applying the concepts learned. I/We have constructed the
* functions and their respective algorithms and corresponding code by myself/ourselves.
* The program was run, tested, and debugged by my/our own efforts. I/We further certify
* that I/we have not copied in part or whole or otherwise plagiarized the work of
* other students and/or persons.
*
* <Bobadilla, James Ron> (DLSU ID# <12507172>)
* <Culili, John Lenard> (DLSU ID# <12504858>)
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#define HOME_ADVANTAGE 3

/**
 * Represents a basketball player's season statistics, including personal 
 * identification and cumulative and calculated performance metrics.
 */
struct Player
{
    char lastName[20]; // The player's family name
    int jerseyNumber; // Unique identifier on the player's uniform
    int totalPoints; // Cumulative points scored across all games
    int totalRebounds; // Cumulative number of rebounds collected
    int totalAssists; // Cumulative number of successful passes leading to scores
    int gamesPlayed; // Total number of games the player participated in
    float avgPoints; // Mean points scored per game
    float avgRebounds; // Mean rebounds collected per game
    float avgAssists; // Mean assists recorded per game
};

/**
 * Represents a sports team, containing identification details, 
 * the active roster of players, and the current season record.
 */
struct Team
{
    char teamName[20]; // The official name of the team
    char colorCode[15]; // Hex code or name for the team's primary branding
    struct Player lineup[5]; // An array of 5 Player structs representing the starters
    int wins; // Number of games won in the current season
    int losses; // Number of games lost in the current season
};

/**
 * Represents a complete box score and record for a single game, 
 * capturing team identities, final results, and individual player stats.
 */
struct GameRecord
{
    int id; // Unique identifier for the game session
    char home[20]; // Name of the home team
    char away[20]; // Name of the away team
    char homeColor[15]; // Branding color for the home team
    char awayColor[15]; // Branding color for the away team
    char winnerColor[15]; // Branding color for the team that won
    int homeScore; // Final total score for the home team
    int awayScore; // Final total score for the away team
    char winner[20]; // Name of the winning team
    int homePts[5], homeReb[5], homeAst[5]; // Individual points, rebounds, and assists for home starters
    int awayPts[5], awayReb[5], awayAst[5]; // Individual points, rebounds, and assists for away starters
};

/**
 * Maintains a persistent log of all completed game sessions,
 * allowing for historical data retrieval and season tracking.
 */
struct GameHistory
{
    struct GameRecord games[100]; // A collection of up to 100 archived game records
    int count; // The current number of games stored in the history
};

void startingInterface(struct Team teams[], int teamCount, struct GameHistory *history);
void theTipOff(struct Team teams[], int teamCount, struct GameHistory *history);
void theRoadToNationals(struct Team teams[], int teamCount);
void teamScoutingReport(struct Team teams[], int teamCount);
void acePlayerData(struct Team teams[], int teamCount);
void tournamentScorebook(struct GameHistory *history);
void mvpRaceCandidates(struct Team teams[], int teamCount);
void rivalryCheck(struct Team teams[], int teamCount, struct GameHistory *history);
void viewBoxScore(struct Team teams[], int teamCount, struct GameHistory *history);
void manualGameEntry(struct Team *home, struct Team *away, struct GameHistory *history);
void quickSimGame(struct Team *home, struct Team *away, struct GameHistory *history);
void customizeTeams(struct Team teams[], int teamCount);

/**
* Clears leftover data from the input stream.
* @param None
* @return None
* @pre Input buffer contains unread characters (like a trailing newline).
*/
void clearBuffer()
{
    int c; // Variable to store each character temporarily
    
    // Loop until the end of the line or end of the file
    while ((c = getchar()) != '\n' && c != EOF) 
    { 
        // Do nothing
    }
}

/**
* Updates names and player info for a set number of teams.
* @param teams An array of Team structures to be modified.
* @param teamCount The total number of teams to process.
* @return void
* @pre teamCount must be greater than 0 teams array must be initialized.
*/
void customizeTeams(struct Team teams[], int teamCount)
{
    int i, j;
    
    for (i = 0; i < teamCount; i++)
    {
        system("cls"); // Clear the console screen
        printf("==========================================\n");
        printf("            CUSTOMIZE TEAM %d\n", i + 1);
        printf("==========================================\n");
        
        printf("Enter New Team Name (No spaces): ");
        scanf("%19s", teams[i].teamName); // Read team name string
        clearBuffer(); // Clean the buffer after string input
        
        printf("\n--- Edit Players for %s ---\n", teams[i].teamName);
        
        // Inner loop: iterate through 5 players per team
        for (j = 0; j < 5; j++)
        {
            printf("Enter New Player %d Last Name (No spaces): ", j + 1);
            scanf("%19s", teams[i].lineup[j].lastName); // Read player name
            clearBuffer(); // Clean buffer for next input
            
            // Validation loop for jersey numbers
            int validInput = 0; // Flag to track if the number is valid
            
            // Validation loop for jersey numbers
            while (!validInput)
			{
    			printf("Enter %s's Jersey Number (0-99): ", teams[i].lineup[j].lastName);
				// Check if input is a number and within 0-99 range
    			if (scanf("%d", &teams[i].lineup[j].jerseyNumber) == 1 && 
        			teams[i].lineup[j].jerseyNumber >= 0 && 
        			teams[i].lineup[j].jerseyNumber <= 99) 
    			{
        			validInput = 1; // Mark as valid to exit while loop
        			clearBuffer(); // Clean buffer after successful number read
    			}
				 
    			else 
    			{
        			clearBuffer(); // Clean buffer if user typed letters or out of range numbers
        			printf("Invalid input. Please enter a number between 0 and 99.\n\n");
    			}
			}
            
            printf("\n");
        }
    }
    
    printf("\nAll teams and players customized successfully!\n");
    system("pause"); // Wait for user to press a key before returning
}

/**
* Handles the selection of two teams for a game and initiates either a manual or simulated match.
* @param teams An array of Team structures containing the available teams.
* @param teamCount The total number of teams available in the teams array.
* @param history A pointer to the GameHistory structure to record the match results.
* @return void
* @pre teams array must be initialized, teamCount must be > 1, and history pointer must be valid.
*/
void theTipOff(struct Team teams[], int teamCount, struct GameHistory *history) 
{ 
    //setting up empty spots for the two teams that will play
    int homeIndex = -1; 
    int awayIndex = -1; 
    int i; 
    int mode; 
    int valid = 0; 

    // keep doing this loop until the user picks two valid teams
    while (!valid) 
    { 
        system("cls"); 

        printf("*** THE TIP-OFF: SELECT THE TEAMS ***\n\n"); 
        
        // show a list of all the teams on the screen so the user can choose
        for(i = 0; i < teamCount; i++) 
		{ 
            printf("  [%d] %s%s\033[0m\n", i, teams[i].colorCode, teams[i].teamName); 
        } 
        printf("\n"); 

        // ask the user to type the number for the home
        printf("Home Team Index: "); 
        if (scanf("%d", &homeIndex) != 1) 
		{ 
            clearBuffer(); 
            homeIndex = -1; 
        } 
		
		else 
		{ 
            clearBuffer(); 
        } 

        // ask the user to type the number for the away
        printf("Away Team Index: "); 
        if (scanf("%d", &awayIndex) != 1) 
		{ 
            clearBuffer(); 
            awayIndex = -1; 
        } 
		
		else 
		{ 
            clearBuffer(); 
        } 

        // check if real teams and did they pick two different teams
        if (homeIndex >= 0 && homeIndex < teamCount && awayIndex >= 0 && awayIndex < teamCount && homeIndex != awayIndex) 
        { 
            // stop asking
            valid = 1; 
        } 
        
        else 
        { 
            // made a mistake try again
            printf("\nInvalid selection. Please enter distinct valid team indices.\n"); 
            system("pause"); 
        } 
    } 

    // keep asking how they want to play the game until they give a valid answer
    do 
    { 
        system("cls"); 

        printf("Home Team: %s%s\033[0m\n", teams[homeIndex].colorCode, teams[homeIndex].teamName); 
        printf("Away Team: %s%s\033[0m\n\n", teams[awayIndex].colorCode, teams[awayIndex].teamName); 

        // show them the two ways to play
        printf("[1] MANUAL ENTRY\n"); 
        printf("[2] QUICK SIM\n"); 
        printf("Selection: "); 

        // read
        if (scanf("%d", &mode) != 1) 
		{ 
            clearBuffer(); 
            mode = 0; 
        } 
		
		else 
		{ 
            clearBuffer(); 
        } 

        // If they chose 1, launch the manual game. If 2, let the computer simulate it
        if (mode == 1) 
        {
        	manualGameEntry(&teams[homeIndex], &teams[awayIndex], history);	
		} 
		
        else if (mode == 2)
        {
        	quickSimGame(&teams[homeIndex], &teams[awayIndex], history); 
		}
            
        else 
        { 
            // If they did not type 1 or 2 try again
            printf("Invalid input! Please enter 1 or 2.\n"); 
            system("pause"); 
        } 

    } while (mode != 1 && mode != 2); 

    system("pause"); 
}

/**
* Calculates team standings based on win percentage, displays a ranked
* leaderboard and saves all league and player data to an external text file.
* @param teams An array of Team structures containing season statistics and rosters.
* @param teamCount The total number of teams in the league.
* @return void
* @pre The teams array must be populated with valid win/loss data and player statistics.
*/
void theRoadToNationals(struct Team teams[], int teamCount)
{
    int i, j;

    // Setup lists for math
    float winPercent[teamCount];
    int gamesPlayed[teamCount];
    int index[teamCount];

    // Number all the teams
    for(i = 0; i < teamCount; i++)
    {
        index[i] = i;
    }

    // Calculate their win percentage
    for(i = 0; i < teamCount; i++)
    {
        gamesPlayed[i] = teams[i].wins + teams[i].losses;

        if(gamesPlayed[i] > 0)
        {
        	winPercent[i] = ((float)teams[i].wins / gamesPlayed[i]) * 100.0;
		}
		
        else
        {
        winPercent[i] = 0.0;	
		}
            
    }

    // Sort best to worst
    for(i = 0; i < teamCount - 1; i++)
    {
        for(j = i + 1; j < teamCount; j++)
        {
            if(winPercent[index[i]] < winPercent[index[j]])
            {
                int temp = index[i];
                index[i] = index[j];
                index[j] = temp;
            }
        }
    }

    system("cls");

    // Draw the scoreboard box
    printf("=====================================================\n");
    printf("                    TEAM STANDINGS\n");
    printf("=====================================================\n");
    printf("+-------+-----------------+-------+-------+---------+\n");
    printf("| RANK  | TEAM            | WINS  | LOSS  | WIN PCT |\n");
    printf("+-------+-----------------+-------+-------+---------+\n");

    // Print teams in order
    for(i = 0; i < teamCount; i++)
    {
        int t = index[i];
        
        printf("| %-5d | %s%-7s\033[0m         | %-5d | %-5d | %-6.1f %%|\n",
               i + 1,
               teams[t].colorCode, teams[t].teamName,
               teams[t].wins,
               teams[t].losses,
               winPercent[t]);
    }

    printf("+-------+-----------------+-------+-------+---------+\n");

    
    FILE *fp;

    // Open a save file
    fp = fopen("leaguedata.txt", "w"); 
    
    // Save team, player stats
    for(i = 0; i < teamCount; i++)
    {
        
        fprintf(fp, "%s: %d-%d\n", teams[i].teamName, teams[i].wins, teams[i].losses);
        
        for(j = 0; j < 5; j++)
        {
            fprintf(fp, "%-8s (%d): %d/%d/%d (%.1f/%.1f/%.1f) %d games\n", 
                    teams[i].lineup[j].lastName,
                    teams[i].lineup[j].jerseyNumber,
                    teams[i].lineup[j].totalPoints,
                    teams[i].lineup[j].totalRebounds,
                    teams[i].lineup[j].totalAssists,
                    teams[i].lineup[j].avgPoints,
                    teams[i].lineup[j].avgRebounds,
                    teams[i].lineup[j].avgAssists,
                    teams[i].lineup[j].gamesPlayed);
        }
        
        fprintf(fp, "\n");
    }
    
    // Close the saved file
    fclose(fp);
    
    system("pause");
}

/**
* Generates and displays a team-level scouting report based on user-selected filters.
* @param teams An array of Team structures containing lineup information and statistics.
* @param teamCount The total number of teams in the teams array.
* @return void
* @pre The teams array must be initialized and each team's lineup must contain 5 players.
*/
void teamScoutingReport(struct Team teams[], int teamCount)
{
    int choice = 0;
    int i, j;

    system("cls");

    // Get user sort choice
    while (choice < 1 || choice > 4) 
    {
        printf("FILTER: [1]Pts [2]Reb [3]Ast [4]Alpha: ");
        if (scanf("%d", &choice) != 1) 
		{
            clearBuffer();
            choice = 0;
        } 
        
		else 
		{
            clearBuffer();
        }

        if (choice < 1 || choice > 4) 
		{
            printf("Invalid choice. Please enter a number between 1 and 4.\n");
        }
    }

    // Set up stat lists
    float teamAvgPts[teamCount];
    float teamAvgReb[teamCount];
    float teamAvgAst[teamCount];
    int index[teamCount];

    // Add up player stats
    for(i = 0; i < teamCount; i++)
    {
        teamAvgPts[i] = 0;
        teamAvgReb[i] = 0;
        teamAvgAst[i] = 0;
        index[i] = i;

        for(j = 0; j < 5; j++)
        {
            teamAvgPts[i] += teams[i].lineup[j].avgPoints;
            teamAvgReb[i] += teams[i].lineup[j].avgRebounds;
            teamAvgAst[i] += teams[i].lineup[j].avgAssists;
        }
    }

    // Sort teams by choice
    for(i = 0; i < teamCount - 1; i++)
    {
        for(j = i + 1; j < teamCount; j++)
        {
            int swap = 0;

            // Check if needs swap
            if(choice == 1 && teamAvgPts[index[i]] < teamAvgPts[index[j]])
                swap = 1;
            else if(choice == 2 && teamAvgReb[index[i]] < teamAvgReb[index[j]])
                swap = 1;
            else if(choice == 3 && teamAvgAst[index[i]] < teamAvgAst[index[j]])
                swap = 1;
            else if(choice == 4 &&
                    strcmp(teams[index[i]].teamName,
                           teams[index[j]].teamName) > 0)
                swap = 1;

            // Swap the teams
            if(swap)
            {
                int temp = index[i];
                index[i] = index[j];
                index[j] = temp;
            }
        }
    }

    system("cls");

    // Draw the table top
    printf("=================================================\n");
    printf("               TEAM SCOUTING REPORT\n");
    printf("=================================================\n");
    printf("+-----------------+---------+---------+---------+\n");
    printf("| TEAM            | AVG PTS | AVG REB | AVG AST |\n");
    printf("+-----------------+---------+---------+---------+\n");

    // Print the sorted teams
    for(i = 0; i < teamCount; i++)
    {
        int t = index[i];

        printf("| %s%-7s\033[0m         | %-7.2f | %-7.2f | %-7.2f |\n",
               teams[t].colorCode, teams[t].teamName,
               teamAvgPts[t],
               teamAvgReb[t],
               teamAvgAst[t]);
    }

    printf("+-----------------+---------+---------+---------+\n");

    system("pause");
}

/**
* Collects all players from every team into one list to find the best performers.
* @param teams The list of all basketball teams.
* @param teamCount how many teams there are.
* @return void
* @pre The teams must have players and stats already loaded.
*/
void acePlayerData(struct Team teams[], int teamCount)
{
    int choice = 0;
    int i, j;
    int totalPlayers = teamCount * 5;
    
    char lastname[20];
    char team[20];

    // Setup lists for sorting
    struct Player tempPlayers[4 * 5];
    char tempTeams[4 * 5][20];
    char tempColors[4 * 5][15]; 

    int index = 0;

    system("cls");

    // Ask how to sort
    while (choice < 1 || choice > 4) 
    {
        printf("FILTER: [1]Pts [2]Reb [3]Ast [4]Alpha: ");
        if (scanf("%d", &choice) != 1) 
		{
            clearBuffer();
            choice = 0;
        } 
		
		else 
		{
            clearBuffer();
        }

        if (choice < 1 || choice > 4) 
		{
            printf("Invalid choice. Please enter a number between 1 and 4.\n");
        }
    }
    
    // Put players in one list
    for(i = 0; i < teamCount; i++)
    {
        for(j = 0; j < 5; j++)
        {
            tempPlayers[index] = teams[i].lineup[j];
            strcpy(tempTeams[index], teams[i].teamName);
            strcpy(tempColors[index], teams[i].colorCode);
            index++;
        }
    }

    // Sort by your choice
    for(i = 0; i < totalPlayers - 1; i++)
    {
        for(j = i + 1; j < totalPlayers; j++)
        {
            int swap = 0;

            if(choice == 1 && tempPlayers[i].avgPoints < tempPlayers[j].avgPoints)
                swap = 1;
            else if(choice == 2 && tempPlayers[i].avgRebounds < tempPlayers[j].avgRebounds)
                swap = 1;
            else if(choice == 3 && tempPlayers[i].avgAssists < tempPlayers[j].avgAssists)
                swap = 1;
            else if(choice == 4 &&
                    strcmp(tempPlayers[i].lastName, tempPlayers[j].lastName) > 0)
                swap = 1;

            if(swap)
            {
                struct Player temp = tempPlayers[i];
                tempPlayers[i] = tempPlayers[j];
                tempPlayers[j] = temp;

                char tempName[20];
                strcpy(tempName, tempTeams[i]);
                strcpy(tempTeams[i], tempTeams[j]);
                strcpy(tempTeams[j], tempName);

                char tempColor[15];
                strcpy(tempColor, tempColors[i]);
                strcpy(tempColors[i], tempColors[j]);
                strcpy(tempColors[j], tempColor);
            }
        }
    }
    
    system("cls");

    // Draw the table top
    printf("==============================================\n");
    printf("               ACE PLAYER DATA\n");
    printf("==============================================\n");
    printf("+----------+---------+-------+-------+-------+\n");
    printf("| %-8s | %-7s | %-5s | %-5s | %-5s |\n", 
    "PLAYER", "TEAM", "PTS", "REB", "AST");
    printf("+----------+---------+-------+-------+-------+\n");

    // Decide how many to show
    int displayLimit;
    if (choice == 4)
    {
        displayLimit = totalPlayers;
    }
    
    else
    {
        displayLimit = 5;
    }

    if (displayLimit > totalPlayers) 
    {
        displayLimit = totalPlayers;
    }

    // Print the sorted players
    for(i = 0; i < displayLimit; i++) 
    {
        if(tempPlayers[i].gamesPlayed > 0)   
        {
            strcpy(lastname, tempPlayers[i].lastName);
            strcpy(team, tempTeams[i]);
            float avgpts = tempPlayers[i].avgPoints ;
            float avgreb = tempPlayers[i].avgRebounds ;
            float avgast = tempPlayers[i].avgAssists ;
            
            printf("| %s%-8s\033[0m | %s%-7s\033[0m | %-5.1f | %-5.1f | %-5.1f |\n",
                    tempColors[i], lastname, tempColors[i], team, avgpts, avgreb, avgast);
                    
            printf("+----------+---------+-------+-------+-------+\n");
        }
    }

    system("pause");
}

/**
* Shows a list of all games played so far, including scores and winners.
* @param history A pointer to the record of all past games.
* @return void
* @pre The history pointer must be valid and not empty.
*/
void tournamentScorebook(struct GameHistory *history)
{
    int i;

    // Clear the screen
    system("cls");

    // Draw the table top
    printf("==================================================\n");
    printf("                    GAME HISTORY\n");
    printf("==================================================\n");
    printf("+----+---------+---------+-------------+---------+\n");
    printf("| ID | HOME    | AWAY    | FINAL SCORE | WINNER  |\n");
    printf("+----+---------+---------+-------------+---------+\n");

    // Loop through past games
    for(i = 0; i < history->count; i++)
    {
        // Print the game stats
        printf("| %-2d | %s%-7s\033[0m | %s%-7s\033[0m | %4d - %-4d | %s%-7s\033[0m |\n",
               history->games[i].id,
               history->games[i].homeColor, history->games[i].home,
               history->games[i].awayColor, history->games[i].away,
               history->games[i].homeScore,
               history->games[i].awayScore,
               history->games[i].winnerColor, history->games[i].winner);

        printf("+----+---------+---------+-------------+---------+\n");
    }

    // Check if no games
    if(history->count == 0)
    {
        // Tell user it is empty
        printf("|                NO GAMES PLAYED YET             |\n");
        printf("+------------------------------------------------+\n");
    }

    // Pause the screen
    system("pause");
}

/**
* Ranks the best players based on a formula and shows the top 5 candidates.
* @param teams The list of teams with their players.
* @param teamCount How many teams are in the league.
* @return void
* @pre Teams and players must have stats from games they have played.
*/
void mvpRaceCandidates(struct Team teams[], int teamCount)
{
    int i, j, index = 0;

    // Setup lists for sorting
    struct Player tempPlayers[4 * 5];
    char tempTeams[4 * 5][20];
    char tempColors[4 * 5][15];
    float statPoints[4 * 5];
    
    // Loop through all players
    for(i = 0; i < teamCount; i++)
    {
        for(j = 0; j < 5; j++)
        {
            // Check if they played
            if(teams[i].lineup[j].gamesPlayed > 0)
            {
                tempPlayers[index] = teams[i].lineup[j];
                strcpy(tempTeams[index], teams[i].teamName);
                strcpy(tempColors[index], teams[i].colorCode);

                // Calculate total MVP points
                statPoints[index] = 
                    10 * teams[i].lineup[j].avgPoints + 
                     5 * teams[i].lineup[j].avgRebounds + 
                     3 * teams[i].lineup[j].avgAssists;

                index++;
            }
        }
    }
    
    // Sort best to worst
    for(i = 0; i < index - 1; i++)
    {
        for(j = i + 1; j < index; j++)
        {
            if(statPoints[i] < statPoints[j])
            {
                float tempSP = statPoints[i];
                statPoints[i] = statPoints[j];
                statPoints[j] = tempSP;

                struct Player tempPlayer = tempPlayers[i];
                tempPlayers[i] = tempPlayers[j];
                tempPlayers[j] = tempPlayer;

                char tempTeam[20];
                strcpy(tempTeam, tempTeams[i]);
                strcpy(tempTeams[i], tempTeams[j]);
                strcpy(tempTeams[j], tempTeam);

                char tempColor[15];
                strcpy(tempColor, tempColors[i]);
                strcpy(tempColors[i], tempColors[j]);
                strcpy(tempColors[j], tempColor);
            }
        }
    }

    system("cls");

    // Draw the table top
    printf("================================================\n");
    printf("                    MVP RACE\n");
    printf("================================================\n");
    printf("+------+----------+---------+------------------+\n");
    printf("| RANK | PLAYER   | TEAM    | STAT POINTS (SP) |\n");
    printf("+------+----------+---------+------------------+\n");

    // Show max five players
    int limit;
    if (index < 5) 
    {
        limit = index;
    } 
    
    else 
    {
        limit = 5;
    }

    // Print the top players
    for(i = 0; i < limit; i++)
    {
        printf("| %-4d | %s%-8s\033[0m | %s%-7s\033[0m | %-16.2f |\n",
               i + 1,
               tempColors[i], tempPlayers[i].lastName,
               tempColors[i], tempTeams[i],
               statPoints[i]);

        printf("+------+----------+---------+------------------+\n");
    }

    // Check if list empty
    if(index == 0)
    {
        printf("|            NO PLAYER DATA AVAILABLE          |\n");
        printf("+----------------------------------------------+\n");
    }

    system("pause");
}

/**
* Compares two teams to show their head-to-head match history and total wins against each other.
* @param teams The list of teams in the league.
* @param teamCount The total number of teams available.
* @param history A pointer to the record of all games played.
* @return void
* @pre The history record must be initialized and teams must exist in the array.
*/
void rivalryCheck(struct Team teams[], int teamCount, struct GameHistory *history)
{
    int i;
    int first, second;
    int winsFirst = 0;
    int winsSecond = 0;
    int valid = 0;

    system("cls");

    printf("*** SELECT TEAMS FOR H2H ANALYSIS ***\n\n");

    // Print list of teams
    for(i = 0; i < teamCount; i++)
    {
        printf("  [%d] %s%s\033[0m\n", i, teams[i].colorCode, teams[i].teamName);
    }

    // Pick two real teams
    while (!valid)
    {
        printf("\nSelect First Team Index: ");
        if (scanf("%d", &first) != 1) 
		{ 
			clearBuffer(); first = -1; 
		}
		
        else 
		{
			clearBuffer();
		}
		
        printf("Select Second Team Index: ");
        if (scanf("%d", &second) != 1) 
		{ 
			clearBuffer(); 
			second = -1; 
		}
		
        else 
		{
			clearBuffer();
		}
		
        if (first >= 0 && first < teamCount && second >= 0 && second < teamCount && first != second)
        {
            valid = 1;
        }
        
        else
        {
            printf("Invalid team selection. Please enter distinct valid team indices.\n");
        }
    }

    system("cls");

    // Print the rivalry header
    printf("       --- %s%s\033[0m VS %s%s\033[0m HISTORY ---\n",
           teams[first].colorCode, teams[first].teamName,
           teams[second].colorCode, teams[second].teamName);

    printf("+----+-------------+-------------+-------------+\n");
    printf("| ID | HOME        | AWAY        | SCORE       |\n");
    printf("+----+-------------+-------------+-------------+\n");

    int found = 0;

    // Search game history records
    for(i = 0; i < history->count; i++)
    {
        struct GameRecord g = history->games[i];

        // Check if teams match
        int match =
            (strcmp(g.home, teams[first].teamName) == 0 &&
             strcmp(g.away, teams[second].teamName) == 0)
            ||
            (strcmp(g.home, teams[second].teamName) == 0 &&
             strcmp(g.away, teams[first].teamName) == 0);

        if(match)
        {
            found = 1;

            // Print the game score
            printf("| %-2d | %s%-11s\033[0m | %s%-11s\033[0m | %4d - %-4d |\n",
                   g.id,
                   g.homeColor, g.home,
                   g.awayColor, g.away,
                   g.homeScore,
                   g.awayScore);

            // Add to win count
            if(strcmp(g.winner, teams[first].teamName) == 0)
            {
                winsFirst++;
			}
			
            else if(strcmp(g.winner, teams[second].teamName) == 0)
            {
				winsSecond++;
			}
        }
    }

    printf("+----+-------------+-------------+-------------+\n");

    // Print final win summary
    if(!found)
    {
        printf("\nNo games found between these teams.\n");
    }
    
    else
    {
        printf("\nSUMMARY:\n");
        printf(" %s%-10s\033[0m Wins: %d\n", teams[first].colorCode, teams[first].teamName, winsFirst);
        printf(" %s%-10s\033[0m Wins: %d\n", teams[second].colorCode, teams[second].teamName, winsSecond);
    }

    system("pause");
}

/**
* Displays a list of games, saves them to a file, and shows detailed stats for a specific game ID.
* @param teams The list of all basketball teams and their players.
* @param teamCount The number of teams available in the league.
* @param history A pointer to the collection of games played.
* @return void
* @pre The history pointer must be valid and contain at least one recorded game.
*/
void viewBoxScore(struct Team teams[], int teamCount, struct GameHistory *history)
{
    int i, j, k;
    int id;
    int found = 0;
    int validId = 0;

    system("cls");

    // Draw the table top
    printf("==================================================\n");
    printf("                    GAME HISTORY\n");
    printf("==================================================\n");
    printf("+----+---------+---------+-------------+---------+\n");
    printf("| ID | HOME    | AWAY    | FINAL SCORE | WINNER  |\n");
    printf("+----+---------+---------+-------------+---------+\n");

    // Open save files
    FILE *fp = fopen("history.txt", "w");
    FILE *fpBox = fopen("boxscore.txt", "w"); 

    // Show all past games
    for(i = 0; i < history->count; i++)
    {
        printf("| %-2d | %s%-7s\033[0m | %s%-7s\033[0m | %4d - %-4d | %s%-7s\033[0m |\n",
               history->games[i].id,
               history->games[i].homeColor, history->games[i].home,
               history->games[i].awayColor, history->games[i].away,
               history->games[i].homeScore,
               history->games[i].awayScore,
               history->games[i].winnerColor, history->games[i].winner);

        printf("+----+---------+---------+-------------+---------+\n");
        
        // Save stats to file
        if (fp != NULL) 
		{
            fprintf(fp, "%-3d | %7s vs %7s | %-3d- %-3d\n",
                       history->games[i].id,
                       history->games[i].home,
                       history->games[i].away,
                       history->games[i].homeScore,
                       history->games[i].awayScore);
        }

        if (fpBox != NULL) 
		{
            int hIdx = -1, aIdx = -1;
            
            for(j = 0; j < teamCount; j++) 
			{
                if(strcmp(teams[j].teamName, history->games[i].home) == 0) hIdx = j;
                if(strcmp(teams[j].teamName, history->games[i].away) == 0) aIdx = j;
            }

            if(hIdx != -1 && aIdx != -1) 
			{
                for(k = 0; k < 5; k++) 
				{
                    fprintf(fpBox, "%-3d | %-7s | %-8s | %-2d | %-2d | %-2d\n",
                        history->games[i].id, teams[hIdx].teamName, teams[hIdx].lineup[k].lastName,
                        history->games[i].homePts[k], history->games[i].homeReb[k], history->games[i].homeAst[k]);
                }
                
                for(k = 0; k < 5; k++) 
				{
                    fprintf(fpBox, "%-3d | %-7s | %-8s | %-2d | %-2d | %-2d\n",
                        history->games[i].id, teams[aIdx].teamName, teams[aIdx].lineup[k].lastName,
                        history->games[i].awayPts[k], history->games[i].awayReb[k], history->games[i].awayAst[k]);       
                }
            }
        }
    }
    
    // Close the save files
    if (fp != NULL) fclose(fp);
    if (fpBox != NULL) fclose(fpBox);

    // Ask for game number
    while (!validId)
    {
        printf("\nEnter Game ID to look up: ");
        if (scanf("%d", &id) == 1)
        {
            clearBuffer();
            validId = 1;
        }
        
        else
        {
            clearBuffer();
            printf("Invalid input. Please enter a valid numerical ID.\n");
        }
    }

    // Find that specific game
    for(i = 0; i < history->count; i++)
    {
        if(history->games[i].id == id)
        {
            struct GameRecord g = history->games[i];
            found = 1;

            int homeIndex = -1;
            int awayIndex = -1;

            for(j = 0; j < teamCount; j++)
            {
                if(strcmp(teams[j].teamName, g.home) == 0)
                    homeIndex = j;

                if(strcmp(teams[j].teamName, g.away) == 0)
                    awayIndex = j;
            }

            system("cls");

            printf("\n--- BOX SCORE: GAME #%d ---\n", g.id);
            printf("%s%s\033[0m(%d) vs %s%s\033[0m(%d)\n\n",
                   g.homeColor, g.home, g.homeScore,
                   g.awayColor, g.away, g.awayScore);
            
            printf("+-----------------+-----+-----+-----+\n");
            printf("| %s%-15s\033[0m | PTS | REB | AST |\n", g.homeColor, g.home);
            printf("+-----------------+-----+-----+-----+\n");

            int totalPts = 0, totalReb = 0, totalAst = 0;

            // Print home team stats
            for(j = 0; j < 5; j++)
            {
                printf("| %s%-15s\033[0m | %-3d | %-3d | %-3d |\n",
                       teams[homeIndex].colorCode, teams[homeIndex].lineup[j].lastName,
                       g.homePts[j],
                       g.homeReb[j],
                       g.homeAst[j]);

                totalPts += g.homePts[j];
                totalReb += g.homeReb[j];
                totalAst += g.homeAst[j];
            }

            printf("+-----------------+-----+-----+-----+\n");
            printf("| TEAM TOTALS     | %-3d | %-3d | %-3d |\n",
                   totalPts, totalReb, totalAst);
            printf("+-----------------+-----+-----+-----+\n\n");

            totalPts = totalReb = totalAst = 0;

            printf("+-----------------+-----+-----+-----+\n");
            printf("| %s%-15s\033[0m | PTS | REB | AST |\n", g.awayColor, g.away);
            printf("+-----------------+-----+-----+-----+\n");

            // Print away team stats
            for(j = 0; j < 5; j++)
            {
                printf("| %s%-15s\033[0m | %-3d | %-3d | %-3d |\n",
                       teams[awayIndex].colorCode, teams[awayIndex].lineup[j].lastName,
                       g.awayPts[j],
                       g.awayReb[j],
                       g.awayAst[j]);

                totalPts += g.awayPts[j];
                totalReb += g.awayReb[j];
                totalAst += g.awayAst[j];
            }

            printf("+-----------------+-----+-----+-----+\n");
            printf("| TEAM TOTALS     | %-3d | %-3d | %-3d |\n",
                   totalPts, totalReb, totalAst);
            printf("+-----------------+-----+-----+-----+\n");
        }
    }

    // Game was not found
    if(!found)
        printf("Game ID not found.\n");

    system("pause");
}

/**
* Lets the user type in scores and stats for a game between two teams. 
* It updates player averages, handles overtime, and saves the game in the history.
* @param home A pointer to the home team structure.
* @param away A pointer to the away team structure.
* @param history A pointer to the tournament's game history records.
* @return void
* @pre home and away teams must have rosters with 5 players each.
*/
void manualGameEntry(struct Team *home, struct Team *away, struct GameHistory *history)
{
    int homeScore = 0;
    int awayScore = 0;
    int pts, reb, ast;
    int i;
    int validInput;

    system("cls");

    // Start a new game
    struct GameRecord *g = &history->games[history->count];
    g->id = history->count + 1;
    strcpy(g->home, home->teamName);
    strcpy(g->homeColor, home->colorCode);
    strcpy(g->away, away->teamName);
    strcpy(g->awayColor, away->colorCode);
    
    // Print game start banner
    printf(">>> THE WHISTLE BLOWS: %s%s\033[0m VS %s%s\033[0m <<<\n\n",
           home->colorCode, home->teamName, away->colorCode, away->teamName);

    // Get home team stats
    for(i = 0; i < 5; i++)
    {
        validInput = 0;
        while(validInput == 0)
        {
            printf(" %s%s\033[0m (Pts Reb Ast): ", home->colorCode, home->lineup[i].lastName);
            if (scanf("%d %d %d", &pts, &reb, &ast) == 3 && pts >= 0 && reb >= 0 && ast >= 0)
            {
                validInput = 1;
            }
            
            else
            {
                printf(" Invalid input. Please enter 3 non-negative numbers separated by spaces.\n");
            }
            clearBuffer();
        }

        g->homePts[i] = pts;
        g->homeReb[i] = reb;
        g->homeAst[i] = ast;

        home->lineup[i].totalPoints += pts;
        home->lineup[i].totalRebounds += reb;
        home->lineup[i].totalAssists += ast;
        home->lineup[i].gamesPlayed++;

        homeScore += pts;
    }

    printf("\n");

    // Get away team stats
    for(i = 0; i < 5; i++)
    {   
        validInput = 0;
        while(validInput == 0)
        {
            printf(" %s%s\033[0m (Pts Reb Ast): ", away->colorCode, away->lineup[i].lastName);
            if (scanf("%d %d %d", &pts, &reb, &ast) == 3 && pts >= 0 && reb >= 0 && ast >= 0)
            {
                validInput = 1;
            }
            
            else
            {
                printf(" Invalid input. Please enter 3 non-negative numbers separated by spaces.\n");
            }
            
            clearBuffer();
        }

        g->awayPts[i] = pts;
        g->awayReb[i] = reb;
        g->awayAst[i] = ast;

        away->lineup[i].totalPoints += pts;
        away->lineup[i].totalRebounds += reb;
        away->lineup[i].totalAssists += ast;
        away->lineup[i].gamesPlayed++;

        awayScore += pts;
    }

    // Play overtime if tied
    while (homeScore == awayScore)
    {
        printf("\n>>> OVERTIME! SCORE IS TIED AT %d <<<\n\n", homeScore);

        // Overtime home stats
        for(i = 0; i < 5; i++)
        {
            validInput = 0;
            while(validInput == 0)
            {
                printf(" %s%s\033[0m OVERTIME (Pts Reb Ast): ", home->colorCode, home->lineup[i].lastName);
                if (scanf("%d %d %d", &pts, &reb, &ast) == 3 && pts >= 0 && reb >= 0 && ast >= 0)
                {
                    validInput = 1;
                }
                
                else
                {
                    printf(" Invalid input. Please enter 3 non-negative numbers separated by spaces.\n");
                }
                
                clearBuffer();
            }

            g->homePts[i] += pts;
            g->homeReb[i] += reb;
            g->homeAst[i] += ast;

            home->lineup[i].totalPoints += pts;
            home->lineup[i].totalRebounds += reb;
            home->lineup[i].totalAssists += ast;
            homeScore += pts;
        }

        printf("\n");

        // Overtime away stats
        for(i = 0; i < 5; i++)
        {   
            validInput = 0;
            while(validInput == 0)
            {
                printf(" %s%s\033[0m OVERTIME (Pts Reb Ast): ", away->colorCode, away->lineup[i].lastName);
                if (scanf("%d %d %d", &pts, &reb, &ast) == 3 && pts >= 0 && reb >= 0 && ast >= 0)
                {
                    validInput = 1;
                }
                
                else
                {
                    printf(" Invalid input. Please enter 3 non-negative numbers separated by spaces.\n");
                }
                
                clearBuffer();
            }

            g->awayPts[i] += pts;
            g->awayReb[i] += reb;
            g->awayAst[i] += ast;

            away->lineup[i].totalPoints += pts;
            away->lineup[i].totalRebounds += reb;
            away->lineup[i].totalAssists += ast;
            awayScore += pts;
        }
    }

    // Recalculate average stats
    for(i = 0; i < 5; i++)
    {
        if(home->lineup[i].gamesPlayed > 0)
        {
            home->lineup[i].avgPoints = (float)home->lineup[i].totalPoints / home->lineup[i].gamesPlayed;
            home->lineup[i].avgRebounds = (float)home->lineup[i].totalRebounds / home->lineup[i].gamesPlayed;
            home->lineup[i].avgAssists = (float)home->lineup[i].totalAssists / home->lineup[i].gamesPlayed;
        }

        if(away->lineup[i].gamesPlayed > 0)
        {
            away->lineup[i].avgPoints = (float)away->lineup[i].totalPoints / away->lineup[i].gamesPlayed;
            away->lineup[i].avgRebounds = (float)away->lineup[i].totalRebounds / away->lineup[i].gamesPlayed;
            away->lineup[i].avgAssists = (float)away->lineup[i].totalAssists / away->lineup[i].gamesPlayed;
        }
    }

    printf("\n");

    // Determine the winner
    if(homeScore > awayScore)
    {
        printf("%s%s\033[0m Victory!\n", home->colorCode, home->teamName);
        home->wins++;
        away->losses++;
    }
    
    else
    {
        printf("%s%s\033[0m Victory!\n", away->colorCode, away->teamName);
        away->wins++;
        home->losses++;
    }
    
    // Save to game history
    if(history->count < 100)
    {
        g->homeScore = homeScore;
        g->awayScore = awayScore;

        if(homeScore > awayScore) 
		{
            strcpy(g->winner, home->teamName);
            strcpy(g->winnerColor, home->colorCode);
        } 
		
		else 
		{
            strcpy(g->winner, away->teamName);
            strcpy(g->winnerColor, away->colorCode);
        } 

        history->count++;
    }
    
    // Save to text file
    FILE *fp = fopen("boxscore.txt", "a");
    
    if (fp != NULL) 
    {
        for(i = 0; i < 5; i++)
        {
            fprintf(fp, "%-3d | %-7s | %-8s | %-2d | %-2d | %-2d\n",
                g->id, home->teamName, home->lineup[i].lastName,
                g->homePts[i], g->homeReb[i], g->homeAst[i]);
        }
        
        int j;
        for(j = 0; j < 5; j++)
        {
            fprintf(fp, "%-3d | %-7s | %-8s | %-2d | %-2d | %-2d\n",
                g->id, away->teamName, away->lineup[j].lastName,
                g->awayPts[j], g->awayReb[j], g->awayAst[j]);        
        }
        
        fclose(fp);
    }
    
    else
    {
        printf("Error: Could not open boxscore.txt for appending.\n");
    }
}

/**
* Automatically creates scores and stats for a game using random numbers.
* It records the winner, updates player averages, and saves the results to a file.
* @param home A pointer to the home team.
* @param away A pointer to the away team.
* @param history A pointer to the tournament's game history.
* @return void
* @pre The random number generator should be seeded (srand) before calling this.
*/
void quickSimGame(struct Team *home, struct Team *away, struct GameHistory *history)
{
    int homeScore = 0;
    int awayScore = 0;

    system("cls");

    // Create new game record
    struct GameRecord *g = &history->games[history->count];
    g->id = history->count + 1;
    strcpy(g->home, home->teamName);
    strcpy(g->homeColor, home->colorCode);
    strcpy(g->away, away->teamName);
    strcpy(g->awayColor, away->colorCode);

    printf("===== QUICK SIMULATION =====\n\n");

    int i, j, k, l, p;     
    
    printf("Simulating %s%s\033[0m...\n", home->colorCode, home->teamName);

    // Random home team stats
    for(i = 0; i < 5; i++)
    {
        int bonus = rand() % (HOME_ADVANTAGE + 1);
        int pts = (rand() % 31) + bonus;       
        int reb = rand() % 16;       
        int ast = rand() % 11;       

        g->homePts[i] = pts;
        g->homeReb[i] = reb;
        g->homeAst[i] = ast;

        home->lineup[i].totalPoints += pts;
        home->lineup[i].totalRebounds += reb;
        home->lineup[i].totalAssists += ast;
        home->lineup[i].gamesPlayed++;

        homeScore += pts;
    }

    printf("Simulating %s%s\033[0m...\n", away->colorCode, away->teamName);

    // Random away team stats
    for(j = 0; j < 5; j++)
    {
        int pts = rand() % 31;
        int reb = rand() % 16;
        int ast = rand() % 11;

        g->awayPts[j] = pts;
        g->awayReb[j] = reb;
        g->awayAst[j] = ast;

        away->lineup[j].totalPoints += pts;
        away->lineup[j].totalRebounds += reb;
        away->lineup[j].totalAssists += ast;
        away->lineup[j].gamesPlayed++;

        awayScore += pts;
    }

    // Play overtime if tied
    while (homeScore == awayScore)
    {
        printf("\n===== OVERTIME! SCORE TIED AT %d =====\n\n", homeScore);

        printf("Simulating Overtime for %s%s\033[0m...\n", home->colorCode, home->teamName);
        for(i = 0; i < 5; i++)
        {
            int pts = rand() % 8;      
            int reb = rand() % 4;      
            int ast = rand() % 3;       

            g->homePts[i] += pts;
            g->homeReb[i] += reb;
            g->homeAst[i] += ast;

            home->lineup[i].totalPoints += pts;
            home->lineup[i].totalRebounds += reb;
            home->lineup[i].totalAssists += ast;

            homeScore += pts;
        }

        printf("Simulating Overtime for %s%s\033[0m...\n", away->colorCode, away->teamName);
        for(j = 0; j < 5; j++)
        {
            int pts = rand() % 8;
            int reb = rand() % 4;
            int ast = rand() % 3;

            g->awayPts[j] += pts;
            g->awayReb[j] += reb;
            g->awayAst[j] += ast;

            away->lineup[j].totalPoints += pts;
            away->lineup[j].totalRebounds += reb;
            away->lineup[j].totalAssists += ast;

            awayScore += pts;
        }
    }

    // Update player average stats
    for(k = 0; k < 5; k++)
    {
        if(home->lineup[k].gamesPlayed > 0)
        {
            home->lineup[k].avgPoints = (float)home->lineup[k].totalPoints / home->lineup[k].gamesPlayed;

            home->lineup[k].avgRebounds = (float)home->lineup[k].totalRebounds / home->lineup[k].gamesPlayed;

            home->lineup[k].avgAssists = (float)home->lineup[k].totalAssists / home->lineup[k].gamesPlayed;
        }

        if(away->lineup[k].gamesPlayed > 0)
        {
            away->lineup[k].avgPoints = (float)away->lineup[k].totalPoints / away->lineup[k].gamesPlayed;

            away->lineup[k].avgRebounds = (float)away->lineup[k].totalRebounds / away->lineup[k].gamesPlayed;

            away->lineup[k].avgAssists = (float)away->lineup[k].totalAssists / away->lineup[k].gamesPlayed;
        }
    }

    printf("\n===== FINAL SCORE =====\n");
    printf("%s%s\033[0m : %d\n", home->colorCode, home->teamName, homeScore);
    printf("%s%s\033[0m : %d\n", away->colorCode, away->teamName, awayScore);

    // Find the game winner
    if(homeScore > awayScore)
    {
        printf("\nWINNER: %s%s\033[0m\n", home->colorCode, home->teamName);
        home->wins++;
        away->losses++;
    }
    
    else
    {
        printf("\nWINNER: %s%s\033[0m\n", away->colorCode, away->teamName);
        away->wins++;
        home->losses++;
    }

    // Show home box score
    printf("\n===== %s%s\033[0m BOX SCORE =====\n", home->colorCode, home->teamName);
    
	for(l = 0; l < 5; l++)
    {
        printf("%s%-10s\033[0m  PTS:%2d  REB:%2d  AST:%2d\n",
               home->colorCode, home->lineup[l].lastName,
               g->homePts[l],
               g->homeReb[l],
               g->homeAst[l]);
    }

    // Show away box score
    printf("\n===== %s%s\033[0m BOX SCORE =====\n", away->colorCode, away->teamName);
   
    for(p = 0; p < 5; p++)
    {
        printf("%s%-10s\033[0m  PTS:%2d  REB:%2d  AST:%2d\n",
               away->colorCode, away->lineup[p].lastName,
               g->awayPts[p],
               g->awayReb[p],
               g->awayAst[p]);
    }
    
    // Save game to history
    if(history->count < 100)
    {
        g->homeScore = homeScore;
        g->awayScore = awayScore;

        if(homeScore > awayScore) 
		{
            strcpy(g->winner, home->teamName);
            strcpy(g->winnerColor, home->colorCode);
        } 
		
		else 
		{
            strcpy(g->winner, away->teamName);
            strcpy(g->winnerColor, away->colorCode);
        } 

        history->count++;
    }
    
    // Save stats to text file
    FILE *fp = fopen("boxscore.txt", "a");
    
    if (fp != NULL) 
    {
        for(i = 0; i < 5; i++)
        {
            fprintf(fp, "%-3d | %-7s | %-8s | %-2d | %-2d | %-2d\n",
                g->id, home->teamName, home->lineup[i].lastName,
                g->homePts[i], g->homeReb[i], g->homeAst[i]);
        }
        
        for(j = 0; j < 5; j++)
        {
            fprintf(fp, "%-3d | %-7s | %-8s | %-2d | %-2d | %-2d\n",
                g->id, away->teamName, away->lineup[j].lastName,
                g->awayPts[j], g->awayReb[j], g->awayAst[j]);        
        }
        
        fclose(fp);
    }
    
    else
    {
        printf("Error: Could not open boxscore.txt for appending.\n");
    }
}

/**
* Displays the main menu and handles the navigation for the entire tournament app.
* @param teams The array containing all participating teams.
* @param teamCount The total number of teams available.
* @param history A pointer to the tournament's game history records.
* @return void
* @pre The teams and history structures must be properly initialized before calling this.
*/
void startingInterface(struct Team teams[], int teamCount, struct GameHistory *history)
{
    int choice;
    
    // Set game to running
    int running = 1;

    // Loop until user quits
    while (running)
    {
        // Clear the screen
        system("cls");

        // Print the main menu
        printf("==========================================\n");
        printf("    KANAGAWA PREFECTURAL CHAMPIONSHIP\n");
        printf("==========================================\n");
        printf(" [1]  THE TIP-OFF (SIMULATE GAME)\n");
        printf(" [2]  THE ROAD TO NATIONALS (STANDINGS)\n");
        printf(" [3]  TEAM SCOUTING REPORT (AVERAGES)\n");
        printf(" [4]  ACE PLAYER DATA (PLAYER STATS)\n");
        printf(" [5]  TOURNAMENT SCOREBOOK (HISTORY)\n");
        printf(" [6]  MVP RACE CANDIDATES\n");
        printf(" [7]  RIVALRY CHECK (HEAD-TO-HEAD)\n");
        printf(" [8]  VIEW BOX SCORE\n");
        printf(" [9]  LEAVE THE COURT (EXIT)\n");
        printf("==========================================\n");
        printf("ENTER CHOICE: ");
        
        // Read the user choice
        if (scanf("%d", &choice) != 1) 
		{
            clearBuffer();
            choice = 0;
        } 
		
		else 
		{
            clearBuffer();
        }

        // Run the chosen action
        switch (choice)
        {
            case 1: theTipOff(teams, teamCount, history); break;
            case 2: theRoadToNationals(teams, teamCount); break;
            case 3: teamScoutingReport(teams, teamCount); break;
            case 4: acePlayerData(teams, teamCount); break;
            case 5: tournamentScorebook(history); break;
            case 6: mvpRaceCandidates(teams, teamCount); break;
            case 7: rivalryCheck(teams, teamCount, history); break;
            case 8: viewBoxScore(teams, teamCount, history); break;
            
            // Quit the game loop
            case 9: running = 0; break;

            // Handle a bad choice
            default:
                printf("Invalid choice. Please enter a number between 1 and 9.\n");
                system("pause");
        }
    }
}

/**
* The entry point of the Basketball Simulator.
* Initializes the default team rosters, handles the startup menu (New/Custom/Load),
* and saves the game state to "savegame.txt" upon exiting.
* @return int Returns 0 upon successful execution.
*/
int main()
{
    // Start random number generator
    srand(time(NULL));
    
    // Create the default teams
    struct Team teams[4] =
    {
        {
            "Shohoku", "\033[31m",
            {
                {"Sakuragi",10,0,0,0,0,0,0,0},
                {"Rukawa",11,0,0,0,0,0,0,0},
                {"Akagi",4,0,0,0,0,0,0,0},
                {"Mitsui",14,0,0,0,0,0,0,0},
                {"Miyagi",7,0,0,0,0,0,0,0}
            },
            0,0
        },

        {
            "Kainan", "\033[37m",
            {
                {"Maki",4,0,0,0,0,0,0,0},
                {"Jin",6,0,0,0,0,0,0,0},
                {"Takasago",5,0,0,0,0,0,0,0},
                {"Kiyota",10,0,0,0,0,0,0,0},
                {"Muto",7,0,0,0,0,0,0,0}
            },
            0,0
        },

        {
            "Ryonan", "\033[34m",
            {
                {"Sendoh",7,0,0,0,0,0,0,0},
                {"Uozumi",4,0,0,0,0,0,0,0},
                {"Fukuda",13,0,0,0,0,0,0,0},
                {"Koshino",6,0,0,0,0,0,0,0},
                {"Ikegami",5,0,0,0,0,0,0,0}
            },
            0,0
        },

        {
            "Shoyo", "\033[32m",
            {
                {"Fujima",4,0,0,0,0,0,0,0},
                {"Hanagata",5,0,0,0,0,0,0,0},
                {"Nagasawa",6,0,0,0,0,0,0,0},
                {"Takagami",7,0,0,0,0,0,0,0},
                {"Hasegawa",8,0,0,0,0,0,0,0}
            },
            0,0
        }
    };
    
    // Setup empty game history
    struct GameHistory history;
    history.count = 0;

    int startupChoice = 0;
    int validStartup = 0;

    // Loop for start menu
    while (!validStartup)
    {
        system("cls");
        printf("==========================================\n");
        printf("         BASKETBALL SIMULATOR\n");
        printf("==========================================\n");
        printf(" [1] Start New Game (Default Roster)\n");
        printf(" [2] Start New Customized Game\n");
        printf(" [3] Load Saved Game\n");
        printf("==========================================\n");
        printf("ENTER CHOICE: ");
        
        // Get user start choice
        if (scanf("%d", &startupChoice) != 1) 
		{
            clearBuffer();
            startupChoice = 0;
        } 
        
		else 
		{
            clearBuffer();
        }

        // Play with default teams
        if (startupChoice == 1)
        {
            validStartup = 1;
        }
       
	    // Let user customize teams
        else if (startupChoice == 2)
        {
            validStartup = 1;
            customizeTeams(teams, 4);
        }
        
		// Try to load save
        else if (startupChoice == 3)
        {
            FILE *loadFile = fopen("savegame.txt", "r");
            if (loadFile != NULL)
            {
                int i, j, k;

                // Read saved team stats
                for (i = 0; i < 4; i++) 
				{
                    fscanf(loadFile, "%s %d %d", teams[i].teamName, &teams[i].wins, &teams[i].losses);
                    for (j = 0; j < 5; j++) 
					{
                        fscanf(loadFile, "%s %d %d %d %d %d %f %f %f",
                            teams[i].lineup[j].lastName, &teams[i].lineup[j].jerseyNumber,
                            &teams[i].lineup[j].totalPoints, &teams[i].lineup[j].totalRebounds, &teams[i].lineup[j].totalAssists,
                            &teams[i].lineup[j].gamesPlayed, &teams[i].lineup[j].avgPoints, &teams[i].lineup[j].avgRebounds, &teams[i].lineup[j].avgAssists);
                    }
                }

                // Read saved game history
                if (fscanf(loadFile, "%d", &history.count) == 1) 
				{
                    for(i = 0; i < history.count; i++) 
					{
                        fscanf(loadFile, "%d %s %s %d %d %s",
                            &history.games[i].id, history.games[i].home, history.games[i].away,
                            &history.games[i].homeScore, &history.games[i].awayScore, history.games[i].winner);
                            
                        int t;
                        for (t = 0; t < 4; t++) 
						{
                            if (strcmp(history.games[i].home, teams[t].teamName) == 0)
                                strcpy(history.games[i].homeColor, teams[t].colorCode);
                            if (strcmp(history.games[i].away, teams[t].teamName) == 0)
                                strcpy(history.games[i].awayColor, teams[t].colorCode);
                            if (strcmp(history.games[i].winner, teams[t].teamName) == 0)
                                strcpy(history.games[i].winnerColor, teams[t].colorCode);
                        }
                            
                        for(k=0; k<5; k++) 
						{
							fscanf(loadFile, "%d", &history.games[i].homePts[k]);
						}
						
                        for(k=0; k<5; k++) 
						{
							fscanf(loadFile, "%d", &history.games[i].homeReb[k]);
                    	}
                        
						for(k=0; k<5; k++) 
                        {
                        	fscanf(loadFile, "%d", &history.games[i].homeAst[k]);
						}
                        
						for(k=0; k<5; k++) 
                        {
                        	fscanf(loadFile, "%d", &history.games[i].awayPts[k]);
						}
                        
						for(k=0; k<5; k++) 
                        {
                        	fscanf(loadFile, "%d", &history.games[i].awayReb[k]);
						}
                        
						for(k=0; k<5; k++) 
						{
							fscanf(loadFile, "%d", &history.games[i].awayAst[k]);
						}
                    }
                }
                printf("\nSaved progress loaded successfully!\n");
                
                fclose(loadFile);
                validStartup = 1;
                system("pause");
            }
            
            else
            {
                printf("\nNo saved game found! Please start a new game.\n");
                system("pause");
            }
        }
        
        else
        {
            printf("\nInvalid choice. Please enter 1, 2, or 3.\n");
            system("pause");
        }
    }

    // Start the main game
    startingInterface(teams, 4, &history);

    // Open the save file
    FILE *saveFile = fopen("savegame.txt", "w");
    if(saveFile != NULL)
    {
        int i, j, k;

        // Save the team stats
        for (i = 0; i < 4; i++) 
		{
            fprintf(saveFile, "%s %d %d\n", teams[i].teamName, teams[i].wins, teams[i].losses);
            for (j = 0; j < 5; j++) 
			{
                fprintf(saveFile, "%s %d %d %d %d %d %f %f %f\n",
                    teams[i].lineup[j].lastName, teams[i].lineup[j].jerseyNumber,
                    teams[i].lineup[j].totalPoints, teams[i].lineup[j].totalRebounds, teams[i].lineup[j].totalAssists,
                    teams[i].lineup[j].gamesPlayed, teams[i].lineup[j].avgPoints, teams[i].lineup[j].avgRebounds, teams[i].lineup[j].avgAssists);
            }
        }

        // Save the game history
        fprintf(saveFile, "%d\n", history.count);
        for(i = 0; i < history.count; i++) 
		{
            fprintf(saveFile, "%d %s %s %d %d %s\n",
                history.games[i].id, history.games[i].home, history.games[i].away,
                history.games[i].homeScore, history.games[i].awayScore, history.games[i].winner);
                
            for(k=0; k<5; k++) 
			{
				fprintf(saveFile, "%d ", history.games[i].homePts[k]);	
			}
            fprintf(saveFile, "\n");
            
            for(k=0; k<5; k++) 
			{
				fprintf(saveFile, "%d ", history.games[i].homeReb[k]);
			}
            fprintf(saveFile, "\n");
            
            for(k=0; k<5; k++) 
			{
				fprintf(saveFile, "%d ", history.games[i].homeAst[k]);	
			}
            fprintf(saveFile, "\n");
            
            for(k=0; k<5; k++)
			{
				fprintf(saveFile, "%d ", history.games[i].awayPts[k]);
			}
            fprintf(saveFile, "\n");
            
            for(k=0; k<5; k++) 
			{
				fprintf(saveFile, "%d ", history.games[i].awayReb[k]);
			}
            fprintf(saveFile, "\n");
            
            for(k=0; k<5; k++)
			{
				fprintf(saveFile, "%d ", history.games[i].awayAst[k]);	
			}
            fprintf(saveFile, "\n");
            
        }
        
        fclose(saveFile);
    }

    // End the program
    return 0;
}
