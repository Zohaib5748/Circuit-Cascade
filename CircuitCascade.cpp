#define _CRT_SECURE_NO_WARNINGS
// ============================================================
// Circuit Cascade - Phase 2 (everything inside main)
// Name: Muhammad Zohaib Alam
// Phase 2: the complete game with all logic inside main.
// No functions, no global variables, no files.
// ============================================================
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <ctime>
using namespace std;

// ===== STARTER DATA (constants, tables) =====
// ---------- Board ----------
const int ROWS = 8;
const int COLS = 8;
const int CELLS = ROWS * COLS;          // 64

										// ---------- Tile types ----------
const int STRAIGHT = 0;
const int CORNER = 1;
const int TEE = 2;                 // T-junction
const int CROSS = 3;
const int SOURCE = 4;                 // fixed
const int BATTERY = 5;                 // fixed
const int TILE_TYPES = 6;
const char TILE_CODE[TILE_TYPES] = { 'I', 'L', 'T', 'X', 'S', 'B' };

// ---------- Directions ----------
const int DIRS = 4;
const int UP = 0, RIGHT = 1, DOWN = 2, LEFT = 3;
const int ROW_STEP[DIRS] = { -1, 0, 1, 0 };
const int COL_STEP[DIRS] = { 0, 1, 0, -1 };
const char DIR_LETTER[DIRS] = { 'U', 'R', 'D', 'L' };

// Open sides of each tile at rotation 0, in the order UP, RIGHT, DOWN, LEFT.
// A tile with rotation rot is open toward dir when BASE_OPEN[type][(dir - rot + 4) % 4] is true.
const bool BASE_OPEN[TILE_TYPES][DIRS] = {
	{ true,  false, true,  false },   // STRAIGHT (rotation 0 = vertical)
	{ true,  true,  false, false },   // CORNER   (rotation 0 = up and right)
	{ true,  true,  true,  false },   // TEE      (rotation 0 = closed on the left)
	{ true,  true,  true,  true },   // CROSS
	{ true,  true,  true,  true },   // SOURCE
	{ true,  true,  true,  true }    // BATTERY
};

// ---------- Random tiles: chance out of 100 for STRAIGHT, CORNER, TEE, CROSS ----------
const int GEN_WEIGHT[4] = { 30, 35, 25, 10 };

// ---------- Rules ----------
const int MAX_STAGES = 10;         // at most 10 cascade stages after one move
const int MAX_MULTIPLIER = 3;          // stage multiplier: 1, 2, then 3 at most
const int POINTS_PER_TILE = 10;
const int POINTS_BATTERY = 100;
const int BONUS_PER_MOVE = 10;         // victory bonus for each move left
const int START_TRIES = 500;        // attempts to build a start board with no circuit

									// ---------- Levels ----------
const int LEVELS = 3;
const char LEVEL_NAME[LEVELS][20] = { "First Spark", "Twin Cells", "Power Grid" };
const int LEVEL_MOVES[LEVELS] = { 25, 22, 20 };
const int LEVEL_TARGET[LEVELS] = { 400, 1000, 1800 };
const int LEVEL_HINTS[LEVELS] = { 3, 3, 2 };
// '?' = random tile, 'S' = source, 'B' = battery
const char LEVEL_LAYOUT[LEVELS][ROWS][COLS + 1] = {
	{ "????????", "????????", "????????", "S??????B", "????????", "????????", "????????", "????????" },
	{ "???????B", "????????", "????????", "????????", "S???????", "????????", "????????", "???????B" },
	{ "B??????B", "????????", "????????", "???S????", "????????", "????????", "????????", "???B????" }
};

// ---------- High scores ----------
const int MAX_SCORES = 5;
const int NAME_SIZE = 21;              // 20 characters + '\0'

									   // ---------- Text input ----------
const int LINE_SIZE = 200;
const int MAX_TOKENS = 6;
const int TOKEN_SIZE = 20;

// ---------- Test boards (for testing only) ----------
// Set DEV_TEST to 1, 2, 3 or 4 to start every level with test board V1 to V4
// instead of random tiles. Set it back to 0 before you submit.
const int DEV_TEST = 0;
const char TEST_BOARD[4][ROWS][2 * COLS + 1] = {
	{ // V1
		"I0I2I2L1T0T1L3X2",
		"T3L2I0L3L3L1T1L1",
		"I1L1I2T1L3X2T2L3",
		"S0I1I1I0I1I1I1B0",
		"L1L1T2X3L2X3L1L2",
		"T0L0I0I0L1T0X1L1",
		"I0L0I2L1L0I0I0I0",
		"L2I1X1T0L0L1I0L0" },
		{ // V2
			"I0I2I2L1T0T1L3X2",
			"T3L2I0L3L3L1T1L1",
			"I1L1I2I1L3X2T2L3",
			"S0I1I1I0I1I1I1B0",
			"L1L1T2X3L2X3L1L2",
			"T0L0I0I0L1T0X1L1",
			"I0L0I2L1L0I0I0I0",
			"L2I1X1T0L0L1I0L0" },
			{ // V3
				"L3T3L3L3I1L3B0L1",
				"I3X3T1X3L1I2I0X3",
				"I3X3L0I1L3I1I0L3",
				"S0I1I1I0I1I1T2T3",
				"I3T1T3L0L1T2I0X1",
				"I1L0T3L2T0I1I0I0",
				"I1L2L1T0I2I3I0X1",
				"T1T1I0T3L2I0B0L1" },
				{ // V4
					"T0L3T0I3L2T1I3B0",
					"L2I3I2L3L2L1T2T2",
					"I3X1L3I0L1I2T2X1",
					"L3L3I2L1I3L0I3L0",
					"S0I1L1T1I0L1I2L3",
					"L1T2I0I2L2I1X1L2",
					"L3I1L3L2L0L3L1L3",
					"T1X2T3T3I1L3L1L2" }
};

int main() {
	system("");                      // showing color
	srand((unsigned)time(0));        

	char line[LINE_SIZE];            
	char playerName[NAME_SIZE];

	// trimming helpers
	int tStart, tEnd, tLen;

	// level state
	int level, movesLeft, movesTotal, target, hintsLeft, score;
	int type[ROWS][COLS];            
	int rot[ROWS][COLS];             
	bool powered[ROWS][COLS];        
	char message[120];               // line shown under the board

	 // network search
	int queueR[CELLS], queueC[CELLS];   // queue of cells waiting to be processed
	int head, tail;                     // front and end of the queue
	int powTiles, powBatteries;         
	int tries;                          

	// level loop and commands
	bool levelOver, skipDraw, moveAccepted;
	int levelResult;                    // 0 = quit, 1 = won, 2 = lost
	int movesUsed;
	char tokens[MAX_TOKENS][TOKEN_SIZE];   // the words of the command
	int totalWords;                        
	int nums[2];                           // the two numbers (row, col) as typed
	bool numsOk;
	int cmdRow, cmdCol, direction, nbrRow, nbrCol;
	char answer[LINE_SIZE];                // answer to the quit question
	const char DIR_WORD[DIRS][8] = { "above", "right", "below", "left" };

	// stages, scoring, summary numbers
	int stage, multiplier, points;
	int bestStage, cascades;

	// winning, losing, high-score insert
	int bonus, scoreBeforeBonus;
	int hsPos;

	// menu helpers
	int choice, levelChoice;
	bool valid, running;

	// high scores 
	char hsName[MAX_SCORES][NAME_SIZE];
	int  hsScore[MAX_SCORES];
	int  hsLevel[MAX_SCORES];
	int  hsCount = 0;

	// hint search 
	int tType[ROWS][COLS], tRot[ROWS][COLS];
	bool tPow[ROWS][COLS];
	int tTiles, tBatt;
	int bestTiles, hintR, hintC, hintKind, hintTiles;
	bool hintCompletes, trialLegal;
	char numText[4];

	// colours (B2)
	const int C_RESET = 0, C_YELLOW = 1, C_RED = 2, C_GREY = 3, C_WHITE = 4,
		C_PURPLE = 5, C_BLUE = 6, C_GREEN = 7, C_CYAN = 8;
	const char COL[9][12] = {
		"\033[0m",     // reset
		"\033[1;93m",  // yellow. powered
		"\033[1;91m",  // red
		"\033[90m",    // grey
		"\033[97m",    // white
		"\033[1;95m",  // purple
		"\033[1;96m",  // blue
		"\033[1;92m",  // green
		"\033[1;36m"   // cyan
	};

	cout << "============================================================\n";
	cout << "   C I R C U I T   C A S C A D E\n";
	cout << "   Connect the source to the batteries. Trigger cascades.\n";
	cout << "============================================================\n";

	// ===== NAME INPUT (D1) =====
	valid = false;
	while (!valid) {
		cout << "Enter your name: ";
		if (!cin.getline(line, LINE_SIZE))
		{
			if (cin.eof())
				return 0;             // input ended
			cin.clear();              
			cin.ignore(10000, '\n');
			cout << "Invalid name. Use 1 to 20 letters, digits or spaces, with at least one letter.\n";
			continue;
		}

		// DUPLICATE (trim spaces) 1 of 4. name input
		tStart = 0;
		tEnd = (int)strlen(line) - 1;
		while (line[tStart] == ' ')
			tStart++;
		while (tEnd >= tStart && line[tEnd] == ' ')
			tEnd--;
		tLen = tEnd - tStart + 1;               // 0 if empty or all spaces

		bool nameOk = (tLen >= 1 && tLen <= NAME_SIZE - 1);
		int letters = 0;
		for (int i = 0; i < tLen && nameOk; i++)
		{
			char ch = line[tStart + i];
			if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z'))
				letters++;
			else if (!(ch >= '0' && ch <= '9') && ch != ' ')
				nameOk = false;
		}

		if (nameOk && letters >= 1)
		{
			for (int i = 0; i < tLen; i++)
				playerName[i] = line[tStart + i];
			playerName[tLen] = '\0';
			cout << "Welcome, " << playerName << "!\n";
			valid = true;
		}
		else
		{
			cout << "Invalid name. Use 1 to 20 letters, digits or spaces, with at least one letter.\n";
		}
	}

	// ===== MAIN MENU LOOP (D1) =====
	running = true;
	while (running)
	{
		cout << "\nMAIN MENU\n";
		cout << "  1 Play a level\n  2 How to play\n  3 High scores\n  0 Exit\n";

		// DUPLICATE (read a menu number) 1 of 2. main menu, range 0 to 3
		choice = -1;
		valid = false;
		while (!valid)
		{
			cout << "Choice: ";
			if (!cin.getline(line, LINE_SIZE))
			{
				if (cin.eof())
					return 0;
				cin.clear();
				cin.ignore(10000, '\n');
				cout << "Please type a number.\n";
				continue;
			}
			// DUPLICATE (trim spaces) 2 of 4. main menu
			tStart = 0;
			tEnd = (int)strlen(line) - 1;
			while (line[tStart] == ' ')
				tStart++;
			while (tEnd >= tStart && line[tEnd] == ' ')
				tEnd--;
			tLen = tEnd - tStart + 1;

			bool digitsOnly = (tLen > 0);
			for (int i = 0; i < tLen; i++)
			{
				char ch = line[tStart + i];
				if (ch < '0' || ch > '9')
					digitsOnly = false;
			}

			if (!digitsOnly)
			{
				cout << "Please type a number.\n";          
			}
			else if (tLen > 3)
			{
				cout << "Please choose a number from 0 to 3.\n";
			}
			else
			{
				int value = 0;
				for (int i = 0; i < tLen; i++)
					value = value * 10 + (line[tStart + i] - '0');
				if (value < 0 || value > 3)
				{
					cout << "Please choose a number from 0 to 3.\n";
				}
				else
				{
					choice = value;
					valid = true;
				}
			}
		}

		// ===== HOW TO PLAY / HIGH SCORES =====
		if (choice == 0)
		{
			cout << "Goodbye!\n";
			running = false;
		}
		else if (choice == 2)
		{
			cout << "\nHOW TO PLAY\n";
			cout << "  The board is an 8 x 8 grid of wire tiles. Energy leaves the source S and\n";
			cout << "  flows along wires. Two tiles connect only when both have an arm on the shared side.\n";
			cout << "  Rotate or swap tiles to build a path from S to a battery B.\n";
			cout << "\n";
			cout << "  When a battery is powered you complete a CIRCUIT:\n";
			cout << "   - every powered wire tile is removed and replaced by a new random tile;\n";
			cout << "   - points = tiles x 10 x stage multiplier + 100 for each powered battery;\n";
			cout << "   - if the new tiles form another circuit, it is a CASCADE: the next stage\n";
			cout << "     scores again with a bigger multiplier (x2, then x3 at most), up to 10 stages.\n";
			cout << endl;
			cout << "  Each rotate or swap uses one move. Hints and help are free.\n";
			cout << "  Reach the target score before your moves run out to win the level.\n";
			cout << "  Moves you have left give a bonus of 10 points each.\n";
			cout << "\n";
			cout << "COMMANDS (capital or small letters both work)\n";
			cout << "  R row col         Rotate a tile a quarter turn clockwise.   Example: R 4 2\n";
			cout << "  S row col dir     Swap a tile with its neighbour U, D, L or R. Example: S 4 2 R\n";
			cout << "  H                 Hint: suggests a good move (limited, does not use a move)\n";
			cout << "  HELP              Show this list\n";
			cout << "  Q                 Quit the level (asks to confirm)\n";
			cout << endl;
			cout << "SYMBOLS\n";
			cout << "  S = source (energy starts here)     B = battery (connect it to score)\n";
			cout << "  | and - = straight wire   + = corner, T-junction or cross   * = powered wire\n";
			cout << "  Yellow = powered.  White = connected, no power.  Red arm = powered but leads nowhere.\n";
			cout << "  Two tiles connect only when BOTH have an arm on the side they share.\n";
		}
		else if (choice == 3)
		{
			cout << "\nHIGH SCORES\n";
			if (hsCount == 0)
			{
				cout << "No levels completed yet.\n";
			}
			else
			{
				for (int i = 0; i < hsCount; i++)
					cout << (i + 1) << ". " << hsName[i] << "  " << hsScore[i]
					<< "  (level " << hsLevel[i] << ")\n";
			}
		}
		// ===== PLAY A LEVEL =====
		else if (choice == 1)
		{
			cout << "\nCHOOSE A LEVEL\n";
			for (int i = 0; i < LEVELS; i++)
			{
				cout << "  " << (i + 1) << " " << left << setw(12) << LEVEL_NAME[i] << " moves " << setw(3) << LEVEL_MOVES[i]
				<< " target " << setw(5) << LEVEL_TARGET[i] << " hints " << LEVEL_HINTS[i] << "\n";
			}
			cout << "  0 Back\n";

			// DUPLICATE (read a menu number) 2 of 2. level menu, range 0 to LEVELS
			levelChoice = -1;
			valid = false;
			while (!valid)
			{
				cout << "Choice: ";
				if (!cin.getline(line, LINE_SIZE))
				{
					if (cin.eof()) return 0;
					cin.clear();
					cin.ignore(10000, '\n');
					cout << "Please type a number.\n";
					continue;
				}
				// DUPLICATE (trim spaces) 3 of 4. level menu
				tStart = 0;
				tEnd = (int)strlen(line) - 1;
				while (line[tStart] == ' ')
					tStart++;
				while (tEnd >= tStart && line[tEnd] == ' ')
					tEnd--;
				tLen = tEnd - tStart + 1;

				bool digitsOnly = (tLen > 0);
				for (int i = 0; i < tLen; i++)
				{
					char ch = line[tStart + i];
					if (ch < '0' || ch > '9')
						digitsOnly = false;
				}

				if (!digitsOnly)
				{
					cout << "Please type a number.\n";
				}
				else if (tLen > 3)
				{
					cout << "Please choose a number from 0 to " << LEVELS << ".\n";
				}
				else
				{
					int value = 0;
					for (int i = 0; i < tLen; i++)
						value = value * 10 + (line[tStart + i] - '0');   // digit character into number
					if (value < 0 || value > LEVELS)
					{
						cout << "Please choose a number from 0 to " << LEVELS << ".\n";
					}
					else
					{
						levelChoice = value;
						valid = true;
					}
				}
			}

			if (levelChoice != 0)
			{
				// ===== START THE LEVEL (D2) =====
				level = levelChoice - 1;              
				movesLeft = LEVEL_MOVES[level];
				movesTotal = LEVEL_MOVES[level];
				target = LEVEL_TARGET[level];
				hintsLeft = LEVEL_HINTS[level];
				score = 0;
				bestStage = 0;      // biggest single-stage points so far
				cascades = 0;       // moves that gave 2 or more stages
				strcpy(message, "OK. Build a path from S to a battery B.");

				// build the board again while it contains a circuit 
				tries = 0;
				do
				{
					tries++;
					// ----- fill the board -----
					for (int r = 0; r < ROWS; r++)
					{
						for (int c = 0; c < COLS; c++)
						{
							char cell = LEVEL_LAYOUT[level][r][c];
							if (DEV_TEST >= 1)
							{
								char code = TEST_BOARD[DEV_TEST - 1][r][2 * c];
								char rch = TEST_BOARD[DEV_TEST - 1][r][2 * c + 1];
								for (int t = 0; t < TILE_TYPES; t++)
									if (TILE_CODE[t] == code)
										type[r][c] = t;
								rot[r][c] = rch - '0';
							}
							else if (cell == 'S')
							{
								type[r][c] = SOURCE;
								rot[r][c] = 0;
							}
							else if (cell == 'B')
							{
								type[r][c] = BATTERY;
								rot[r][c] = 0;
							}
							else
							{
								// DUPLICATE (weighted random tile) 1 of 2. start board
								int pick = rand() % 100;
								if (pick < GEN_WEIGHT[0])
									type[r][c] = STRAIGHT;
								else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1])
									type[r][c] = CORNER;
								else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1] + GEN_WEIGHT[2])
									type[r][c] = TEE;
								else
									type[r][c] = CROSS;
								rot[r][c] = rand() % 4;
							}
						}
					}

					// ===== NETWORK SEARCH (D5) =====
					// DUPLICATE (network search) 1 of 4. start-board check
					for (int r = 0; r < ROWS; r++)
						for (int c = 0; c < COLS; c++)
							powered[r][c] = false;
					head = 0;
					tail = 0;
					for (int r = 0; r < ROWS; r++)
					{
						for (int c = 0; c < COLS; c++)
						{
							if (type[r][c] == SOURCE)
							{
								powered[r][c] = true;      // mark when adding
								queueR[tail] = r;
								queueC[tail] = c;
								tail++;
							}
						}
					}
					while (head < tail)
					{
						int cr = queueR[head];
						int cc = queueC[head];
						head++;
						for (int d = 0; d < DIRS; d++)
						{
							int nr = cr + ROW_STEP[d];
							int nc = cc + COL_STEP[d];
							if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS)
								continue;
							if (powered[nr][nc])
								continue;
							bool thisOpen = BASE_OPEN[type[cr][cc]][(d - rot[cr][cc] + 4) % 4];
							bool nbrOpen = BASE_OPEN[type[nr][nc]][((d + 2) % 4 - rot[nr][nc] + 4) % 4];
							if (thisOpen && nbrOpen)
							{
								powered[nr][nc] = true;
								queueR[tail] = nr;
								queueC[tail] = nc;
								tail++;
							}
						}
					}
					powTiles = 0;
					powBatteries = 0;
					for (int r = 0; r < ROWS; r++)
					{
						for (int c = 0; c < COLS; c++)
						{
							if (powered[r][c])
							{
								if (type[r][c] == BATTERY) powBatteries++;
								else if (type[r][c] != SOURCE) powTiles++;
							}
						}
					}
				} while(powBatteries > 0 && tries < START_TRIES);

				// ===== LEVEL LOOP (D0) =====
				levelOver = false;
				levelResult = 0;
				movesUsed = 0;
				skipDraw = false;
				while (!levelOver)
				{
					// ===== NETWORK SEARCH (D5) =====
					// DUPLICATE (network search) 2 of 4. level loop
					for (int r = 0; r < ROWS; r++)
						for (int c = 0; c < COLS; c++)
							powered[r][c] = false;

					head = 0;
					tail = 0;
					for (int r = 0; r < ROWS; r++)
					{
						for (int c = 0; c < COLS; c++)
						{
							if (type[r][c] == SOURCE)
							{
								powered[r][c] = true;
								queueR[tail] = r;
								queueC[tail] = c;
								tail++;
							}
						}
					}
					while (head < tail)
					{
						int cr = queueR[head];
						int cc = queueC[head];
						head++;
						for (int d = 0; d < DIRS; d++)
						{
							int nr = cr + ROW_STEP[d];
							int nc = cc + COL_STEP[d];
							if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS)
								continue;
							if (powered[nr][nc])
								continue;
							bool thisOpen = BASE_OPEN[type[cr][cc]][(d - rot[cr][cc] + 4) % 4];
							bool nbrOpen = BASE_OPEN[type[nr][nc]][((d + 2) % 4 - rot[nr][nc] + 4) % 4];
							if (thisOpen && nbrOpen)
							{
								powered[nr][nc] = true;
								queueR[tail] = nr;
								queueC[tail] = nc;
								tail++;
							}
						}
					}
					powTiles = 0;
					powBatteries = 0;
					for (int r = 0; r < ROWS; r++)
					{
						for (int c = 0; c < COLS; c++)
						{
							if (powered[r][c])
							{
								if (type[r][c] == BATTERY)
									powBatteries++;
								else if (type[r][c] != SOURCE)
									powTiles++;
							}
						}
					}

					// ===== SHOW THE SCREEN (D3) =====
					if (!skipDraw)
					{
						cout << "\n============================================================\n";
						cout << " LEVEL " << level + 1 << ": " << LEVEL_NAME[level] << "    Player: " << playerName << "\n";
						cout << " Moves left: " << movesLeft << "/" << movesTotal << "   Score: " << score << " / " << target
						<< "   Hints: " << hintsLeft << "\n";
						cout << "============================================================\n";
						cout << "    ";
						for (int c = 0; c < COLS; c++)
							cout << "  " << COL[C_CYAN] << c + 1 << COL[C_RESET] << "  ";
						cout << "\n";

						for (int r = 0; r < ROWS; r++)
						{
							for (int k = 0; k < 3; k++)
							{
								if (k == 1)
									cout << COL[C_CYAN] << setw(2) << r + 1 << COL[C_RESET] << "  ";
								else
									cout << "    ";

								for (int c = 0; c < COLS; c++)
								{
									bool open[DIRS];
									int ac[DIRS];                 // colour of each arm
									for (int d = 0; d < DIRS; d++)
									{
										open[d] = BASE_OPEN[type[r][c]][(d - rot[r][c] + 4) % 4];
										ac[d] = C_RESET;
										if (open[d])
										{
											int nr = r + ROW_STEP[d];
											int nc = c + COL_STEP[d];
											bool conn = false;
											if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS)
												conn = BASE_OPEN[type[nr][nc]][((d + 2) % 4 - rot[nr][nc] + 4) % 4];
											if (powered[r][c]) ac[d] = conn ? C_YELLOW : C_RED;
											else               ac[d] = conn ? C_WHITE : C_GREY;
										}
									}

									if (k == 0)
									{
										cout << "  ";
										if (open[UP])
											cout << COL[ac[UP]] << "|" << COL[C_RESET];
										else
											cout << " ";
										cout << "  ";
									}
									else if (k == 1)
									{
										if (open[LEFT])
											cout << COL[ac[LEFT]] << "--" << COL[C_RESET];
										else
											cout << "  ";

										char sym;
										int sc;
										if (type[r][c] == SOURCE)
										{
											sym = 'S'; sc = C_PURPLE;
										}
										else if (type[r][c] == BATTERY)
										{
											sym = 'B'; sc = powered[r][c] ? C_GREEN : C_BLUE;
										}
										else if (powered[r][c])
										{
											sym = '*'; sc = C_YELLOW;
										}
										else
										{
											if (type[r][c] == STRAIGHT)
												sym = (rot[r][c] % 2 == 0) ? '|' : '-';
											else
												sym = '+';
											sc = C_WHITE;
										}
										cout << COL[sc] << sym << COL[C_RESET];

										if (open[RIGHT])
											cout << COL[ac[RIGHT]] << "--" << COL[C_RESET];
										else
											cout << "  ";
									}
									else
									{
										cout << "  ";
										if (open[DOWN])
											cout << COL[ac[DOWN]] << "|" << COL[C_RESET];
										else
											cout << " ";
										cout << "  ";
									}
								}
								if (k == 1)
									cout << "  " << COL[C_CYAN] << r + 1 << COL[C_RESET];
								cout << "\n";
							}
						}

						cout << "    ";
						for (int c = 0; c < COLS; c++)
							cout << "  " << COL[C_CYAN] << c + 1 << COL[C_RESET] << "  ";
						cout << "\n" << message << "\n";
						cout << "Commands: R row col | S row col U/D/L/R | H = hint | HELP | Q = quit\n";
					}
					skipDraw = false;

					// ===== READ THE COMMAND (D4) =====
					cout << "> ";
					if (!cin.getline(line, LINE_SIZE))
					{
						if (cin.eof())
							return 0;
						cin.clear();
						cin.ignore(10000, '\n');
						strcpy(message, "Type a command. HELP shows the list.");
						continue;
					}

					// split into words and make them upper case
					totalWords = 0;
					int pos = 0;
					int len = (int)strlen(line);
					while (pos < len)
					{
						while (pos < len && line[pos] == ' ')
							pos++;
						if (pos >= len)
							break;
						int wl = 0;
						while (pos < len && line[pos] != ' ')
						{
							if (totalWords < MAX_TOKENS && wl < TOKEN_SIZE - 1)
							{
								char ch = line[pos];
								if (ch >= 'a' && ch <= 'z')
									ch = (char)(ch - 'a' + 'A');
								tokens[totalWords][wl] = ch;
								wl++;
							}
							pos++;
						}
						if (totalWords < MAX_TOKENS)
							tokens[totalWords][wl] = '\0';
						totalWords++;
					}

					// numbers. tokens 1 and 2 (only meaningful for R and S)
					numsOk = (totalWords >= 3);
					nums[0] = 0;
					nums[1] = 0;
					for (int k = 0; k < 2 && numsOk; k++)
					{
						int wl = (int)strlen(tokens[k + 1]);
						int v = 0;
						for (int i = 0; i < wl; i++)
						{
							char ch = tokens[k + 1][i];
							if (ch < '0' || ch > '9')
								numsOk = false;
							else if (wl <= 9)
								v = v * 10 + (ch - '0');
						}
						nums[k] = (wl > 9) ? 999999 : v;      // huge = outside the board
					}

					// ===== CHECK AND DO THE COMMAND (D4) =====
					moveAccepted = false;

					if (totalWords == 0)
					{
						strcpy(message, "Type a command. HELP shows the list.");
					}
					else if (strcmp(tokens[0], "R") == 0 || strcmp(tokens[0], "ROTATE") == 0)
					{
						cmdRow = nums[0] - 1;                 
						cmdCol = nums[1] - 1;
						if (totalWords != 3 || !numsOk)
						{
							strcpy(message, "Usage: R row col");
						}
						else if (cmdRow < 0 || cmdRow >= ROWS || cmdCol < 0 || cmdCol >= COLS)
						{
							strcpy(message, "Row and column must be 1 to 8.");
						}
						else if (type[cmdRow][cmdCol] == SOURCE || type[cmdRow][cmdCol] == BATTERY)
						{
							strcpy(message, "That tile is fixed and cannot be rotated.");
						}
						else if (type[cmdRow][cmdCol] == CROSS)
						{
							strcpy(message, "A cross looks the same in every direction, so rotating it does nothing.");
						}
						else
						{
							rot[cmdRow][cmdCol] = (rot[cmdRow][cmdCol] + 1) % 4;
							char d1[2] = { (char)('0' + cmdRow + 1), '\0' };
							char d2[2] = { (char)('0' + cmdCol + 1), '\0' };
							strcpy(message, "OK. Rotated the tile at row ");
							strcat(message, d1);
							strcat(message, ", column ");
							strcat(message, d2);
							strcat(message, ".");
							moveAccepted = true;
						}
					}
					else if (strcmp(tokens[0], "S") == 0 || strcmp(tokens[0], "SWAP") == 0)
					{
						cmdRow = nums[0] - 1;
						cmdCol = nums[1] - 1;

						direction = -1;
						if (totalWords == 4)
						{
							if (strcmp(tokens[3], "U") == 0 || strcmp(tokens[3], "UP") == 0)
								direction = UP;
							else if (strcmp(tokens[3], "R") == 0 || strcmp(tokens[3], "RIGHT") == 0)
								direction = RIGHT;
							else if (strcmp(tokens[3], "D") == 0 || strcmp(tokens[3], "DOWN") == 0)
								direction = DOWN;
							else if (strcmp(tokens[3], "L") == 0 || strcmp(tokens[3], "LEFT") == 0)
								direction = LEFT;
						}

						if (totalWords != 4 || !numsOk || direction == -1)
						{
							strcpy(message, "Usage: S row col U/D/L/R");
						}
						else
						{
							nbrRow = cmdRow + ROW_STEP[direction];
							nbrCol = cmdCol + COL_STEP[direction];

							if (cmdRow < 0 || cmdRow >= ROWS || cmdCol < 0 || cmdCol >= COLS ||
								nbrRow < 0 || nbrRow >= ROWS || nbrCol < 0 || nbrCol >= COLS)
							{
								strcpy(message, "Both tiles must be on the board.");
							}
							else if (type[cmdRow][cmdCol] == SOURCE || type[cmdRow][cmdCol] == BATTERY ||
								type[nbrRow][nbrCol] == SOURCE || type[nbrRow][nbrCol] == BATTERY)
							{
								strcpy(message, "Fixed tiles (S and B) cannot be swapped.");
							}
							else
							{
								// DUPLICATE (identical check) 1 of 2. swap command
								bool identical = true;
								for (int d = 0; d < DIRS; d++)
								{
									bool openA = BASE_OPEN[type[cmdRow][cmdCol]][(d - rot[cmdRow][cmdCol] + 4) % 4];
									bool openB = BASE_OPEN[type[nbrRow][nbrCol]][(d - rot[nbrRow][nbrCol] + 4) % 4];
									if (openA != openB)
										identical = false;
								}

								if (identical)
								{
									strcpy(message, "The two tiles are identical, so swapping them changes nothing.");
								}
								else
								{
									int tmp = type[cmdRow][cmdCol];
									type[cmdRow][cmdCol] = type[nbrRow][nbrCol];
									type[nbrRow][nbrCol] = tmp;
									tmp = rot[cmdRow][cmdCol];
									rot[cmdRow][cmdCol] = rot[nbrRow][nbrCol];
									rot[nbrRow][nbrCol] = tmp;

									char d1[2] = { (char)('0' + cmdRow + 1), '\0' };
									char d2[2] = { (char)('0' + cmdCol + 1), '\0' };
									strcpy(message, "OK. Swapped the tile at row ");
									strcat(message, d1);
									strcat(message, ", column ");
									strcat(message, d2);
									strcat(message, " with the tile ");
									strcat(message, DIR_WORD[direction]);
									strcat(message, ".");
									moveAccepted = true;
								}
							}
						}
					}
					else if (strcmp(tokens[0], "H") == 0 || strcmp(tokens[0], "HINT") == 0)
					{
						// ===== HINT (D7) =====
						if (hintsLeft == 0)
						{
							strcpy(message, "No hints left in this level.");
						}
						else
						{
							hintsLeft--;                       // a hint costs a hint, never a move
							hintCompletes = false;
							hintKind = -1;                   
							hintR = 0;
							hintC = 0;
							hintTiles = 0;
							bestTiles = powTiles;              // a move must beat the current network

							 
							for (int r = 0; r < ROWS && !hintCompletes; r++)
							{
								for (int c = 0; c < COLS && !hintCompletes; c++)
								{
									for (int kind = 0; kind < 3 && !hintCompletes; kind++)
									{

										// fresh copy of the real board for every trial
										for (int rr = 0; rr < ROWS; rr++)
											for (int cc = 0; cc < COLS; cc++)
											{
												tType[rr][cc] = type[rr][cc];
												tRot[rr][cc] = rot[rr][cc];
											}

										// is the move legal. if yes, do it on the copy
										trialLegal = true;
										if (kind == 0)
										{
											if (type[r][c] == SOURCE || type[r][c] == BATTERY || type[r][c] == CROSS)
												trialLegal = false;
											else
												tRot[r][c] = (tRot[r][c] + 1) % 4;
										}
										else
										{
											int d = (kind == 1) ? RIGHT : DOWN;
											int nr = r + ROW_STEP[d];
											int nc = c + COL_STEP[d];
											if (nr >= ROWS || nc >= COLS)
											{
												trialLegal = false;
											}
											else if (type[r][c] == SOURCE || type[r][c] == BATTERY ||
												type[nr][nc] == SOURCE || type[nr][nc] == BATTERY)
											{
												trialLegal = false;
											}
											else
											{
												// DUPLICATE (identical check) 2 of 2. hint
												bool same = true;
												for (int dd = 0; dd < DIRS; dd++)
												{
													bool oa = BASE_OPEN[type[r][c]][(dd - rot[r][c] + 4) % 4];
													bool ob = BASE_OPEN[type[nr][nc]][(dd - rot[nr][nc] + 4) % 4];
													if (oa != ob)
														same = false;
												}
												if (same)
												{
													trialLegal = false;
												}
												else
												{
													int tmp = tType[r][c];
													tType[r][c] = tType[nr][nc];
													tType[nr][nc] = tmp;
													tmp = tRot[r][c];
													tRot[r][c] = tRot[nr][nc];
													tRot[nr][nc] = tmp;
												}
											}
										}
										if (!trialLegal)
											continue;

										// ===== NETWORK SEARCH (D5) on the copy =====
										// DUPLICATE (network search) 4 of 4. hint (uses tType, tRot, tPow)
										for (int rr = 0; rr < ROWS; rr++)
											for (int cc = 0; cc < COLS; cc++)
												tPow[rr][cc] = false;
										head = 0;
										tail = 0;
										for (int rr = 0; rr < ROWS; rr++)
										{
											for (int cc = 0; cc < COLS; cc++)
											{
												if (tType[rr][cc] == SOURCE)
												{
													tPow[rr][cc] = true;
													queueR[tail] = rr;
													queueC[tail] = cc;
													tail++;
												}
											}
										}
										while (head < tail)
										{
											int cr = queueR[head];
											int cc = queueC[head];
											head++;
											for (int d = 0; d < DIRS; d++)
											{
												int nr = cr + ROW_STEP[d];
												int nc = cc + COL_STEP[d];
												if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS)
													continue;
												if (tPow[nr][nc])
													continue;
												bool thisOpen = BASE_OPEN[tType[cr][cc]][(d - tRot[cr][cc] + 4) % 4];
												bool nbrOpen = BASE_OPEN[tType[nr][nc]][((d + 2) % 4 - tRot[nr][nc] + 4) % 4];
												if (thisOpen && nbrOpen)
												{
													tPow[nr][nc] = true;
													queueR[tail] = nr;
													queueC[tail] = nc;
													tail++;
												}
											}
										}
										tTiles = 0;
										tBatt = 0;
										for (int rr = 0; rr < ROWS; rr++)
										{
											for (int cc = 0; cc < COLS; cc++)
											{
												if (tPow[rr][cc])
												{
													if (tType[rr][cc] == BATTERY)
														tBatt++;
													else if (tType[rr][cc] != SOURCE)
														tTiles++;
												}
											}
										}

										// checking if some hint complete the battery
										if (tBatt > 0)
										{                     
											hintCompletes = true;
											hintR = r; hintC = c; hintKind = kind;
										}
										else if (tTiles > bestTiles)
										{       
											bestTiles = tTiles;
											hintTiles = tTiles;
											hintR = r; hintC = c; hintKind = kind;
										}
									}
								}
							}

							// build the hint message
							if (hintKind == -1)
							{
								strcpy(message, "Hint: no single move helps. Try to build a path toward a battery.");
							}
							else
							{
								char rowCh[2] = { (char)('0' + hintR + 1), '\0' };
								char colCh[2] = { (char)('0' + hintC + 1), '\0' };
								strcpy(message, "Hint: ");
								if (hintKind == 0)
									strcat(message, "R ");
								else
									strcat(message, "S ");
								strcat(message, rowCh);
								strcat(message, " ");
								strcat(message, colCh);
								if (hintKind == 1) 
									strcat(message, " R");
								if (hintKind == 2)
									strcat(message, " D");

								if (hintCompletes)
								{
									strcat(message, " completes a circuit.");
								}
								else
								{
									strcat(message, " grows the powered network to ");
									int n = 0;
									if (hintTiles >= 10)
										numText[n++] = (char)('0' + hintTiles / 10);
									numText[n++] = (char)('0' + hintTiles % 10);
									numText[n] = '\0';
									strcat(message, numText);
									strcat(message, " tiles.");
								}
							}
						}
					}
					else if (strcmp(tokens[0], "HELP") == 0)
					{
						cout << "\nCOMMANDS\n";
						cout << "  R row col          rotate a tile a quarter turn clockwise (1 move)\n";
						cout << "  S row col U/D/L/R  swap a tile with its neighbour (1 move)\n";
						cout << "  H                  hint (free, limited per level)\n";
						cout << "  HELP               this list (free)\n";
						cout << "  Q                  quit the level (free)\n";
						cout << "SYMBOLS: S source, B battery, * powered wire, | - straight, + corner/T/cross\n";
						skipDraw = true;               // keep the help text on screen
					}
					else if (strcmp(tokens[0], "Q") == 0 || strcmp(tokens[0], "QUIT") == 0)
					{
						cout << "Quit this level? Your score will not be saved. (Y/N): ";
						if (!cin.getline(answer, LINE_SIZE))
						{
							if (cin.eof())
								return 0;
							cin.clear();
							cin.ignore(10000, '\n');
							answer[0] = '\0';
						}
						// DUPLICATE (trim spaces) 4 of 4, quit answer (also made upper case)
						int a1 = 0;
						int a2 = (int)strlen(answer) - 1;
						while (answer[a1] == ' ')
							a1++;
						while (a2 >= a1 && answer[a2] == ' ')
							a2--;
						int aLen = a2 - a1 + 1;
						for (int i = 0; i < aLen; i++)
						{
							char ch = answer[a1 + i];
							if (ch >= 'a' && ch <= 'z')
								ch = (char)(ch - 'a' + 'A');
							answer[i] = ch;
						}
						answer[aLen > 0 ? aLen : 0] = '\0';

						if (strcmp(answer, "Y") == 0 || strcmp(answer, "YES") == 0)
						{
							levelOver = true;
							levelResult = 0;
							cout << "Level quit. Back to the main menu.\n";
						}
						else
						{
							strcpy(message, "OK. Back to the game.");
						}
					}
					else
					{
						strcpy(message, "Unknown command. Type HELP for the list.");
					}

					// ===== AFTER AN ACCEPTED MOVE (D6) =====
					if (moveAccepted)
					{
						movesLeft--;
						movesUsed++;

						// ----- stage loop -----
						stage = 0;
						while (true)
						{

							// ===== NETWORK SEARCH (D5) =====
							// DUPLICATE (network search) 3 of 4, stage loop
							for (int r = 0; r < ROWS; r++)
								for (int c = 0; c < COLS; c++)
									powered[r][c] = false;

							head = 0;
							tail = 0;
							for (int r = 0; r < ROWS; r++)
							{
								for (int c = 0; c < COLS; c++)
								{
									if (type[r][c] == SOURCE)
									{
										powered[r][c] = true;
										queueR[tail] = r;
										queueC[tail] = c;
										tail++;
									}
								}
							}
							while (head < tail)
							{
								int cr = queueR[head];
								int cc = queueC[head];
								head++;
								for (int d = 0; d < DIRS; d++)
								{
									int nr = cr + ROW_STEP[d];
									int nc = cc + COL_STEP[d];
									if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS)
										continue;
									if (powered[nr][nc])
										continue;
									bool thisOpen = BASE_OPEN[type[cr][cc]][(d - rot[cr][cc] + 4) % 4];
									bool nbrOpen = BASE_OPEN[type[nr][nc]][((d + 2) % 4 - rot[nr][nc] + 4) % 4];
									if (thisOpen && nbrOpen)
									{
										powered[nr][nc] = true;
										queueR[tail] = nr;
										queueC[tail] = nc;
										tail++;
									}
								}
							}
							powTiles = 0;
							powBatteries = 0;
							for (int r = 0; r < ROWS; r++)
							{
								for (int c = 0; c < COLS; c++)
								{
									if (powered[r][c])
									{
										if (type[r][c] == BATTERY)
											powBatteries++;
										else if (type[r][c] != SOURCE)
											powTiles++;
									}
								}
							}

							// stop when no battery is powered, 
							if (powBatteries == 0 || stage >= MAX_STAGES)
								break;

							// ----- one stage: points -----
							stage++;
							multiplier = (stage < MAX_MULTIPLIER) ? stage : MAX_MULTIPLIER;
							points = powTiles * POINTS_PER_TILE * multiplier + powBatteries * POINTS_BATTERY;
							score = score + points;
							if (points > bestStage)
								bestStage = points;

							// stage line (coloured)
							if (stage == 1)
								cout << "\n> " << COL[C_GREEN] << "CIRCUIT! Stage 1: ";
							else
								cout << "  " << COL[C_PURPLE] << "CASCADE! Stage " << stage << ": ";
							cout << powTiles << " tiles x " << POINTS_PER_TILE << " x" << multiplier << " + "
								<< powBatteries << (powBatteries == 1 ? " battery" : " batteries")
								<< " x " << POINTS_BATTERY << " = " << points << " points"
								<< COL[C_RESET] << "\n";

							// ----- replace every powered wire tile with a random tile -----
							for (int r = 0; r < ROWS; r++)
							{
								for (int c = 0; c < COLS; c++)
								{
									if (powered[r][c] && type[r][c] != SOURCE && type[r][c] != BATTERY)
									{
										// DUPLICATE (weighted random tile) 2 of 2, replacement
										int pick = rand() % 100;
										if (pick < GEN_WEIGHT[0])
											type[r][c] = STRAIGHT;
										else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1])
											type[r][c] = CORNER;
										else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1] + GEN_WEIGHT[2])
											type[r][c] = TEE;
										else
											type[r][c] = CROSS;
										rot[r][c] = rand() % 4;
									}
								}
							}
							// the loop now goes back to the top, search again
						}

						if (stage == 0)
							strcat(message, " No circuit yet.");
						if (stage >= 2)
							cascades++;

						// ===== WIN CHECK FIRST, THEN LOSS CHECK (D6) =====
						if (score >= target)
						{
							scoreBeforeBonus = score;
							bonus = movesLeft * BONUS_PER_MOVE;
							score = score + bonus;

							cout << "\n*** LEVEL COMPLETE! ***\n";
							cout << "Score " << scoreBeforeBonus << " + bonus " << bonus << " (" << movesLeft << " moves left x " 
							<< BONUS_PER_MOVE << ") = " << score << "\n";
							cout << "Moves used: " << movesUsed << "   Best stage: " << bestStage << " points"
							<< "   Cascades: " << cascades << "\n";

							levelOver = true;
							levelResult = 1;                 // won
						}
						else if (movesLeft == 0)
						{
							cout << "\n*** OUT OF MOVES ***\n";
							cout << "Final score " << score << ", target " << target << ".\n";

							levelOver = true;
							levelResult = 2;                 // lost
						}
					}
				}   // end of level loop

					// ===== ADD HIGH SCORE (D7) =====
				if (levelResult == 1)
				{
					// find the position, after every entry that is equal or higher
					hsPos = hsCount;
					while (hsPos > 0 && hsScore[hsPos - 1] < score)
						hsPos--;

					if (hsPos >= MAX_SCORES)
					{
						cout << "Your score did not make the high-score table.\n";
					}
					else
					{
						// shift lower entries down one place (the last one drops out if full)
						int last = (hsCount < MAX_SCORES) ? hsCount : MAX_SCORES - 1;
						for (int i = last; i > hsPos; i--)
						{
							strcpy(hsName[i], hsName[i - 1]);
							hsScore[i] = hsScore[i - 1];
							hsLevel[i] = hsLevel[i - 1];
						}
						strcpy(hsName[hsPos], playerName);
						hsScore[hsPos] = score;
						hsLevel[hsPos] = level + 1;          
						if (hsCount < MAX_SCORES)
							hsCount++;

						cout << "Your score is in the high-score table!\n";
					}
				}
			}   // end of: if (levelChoice != 0)
		}       // end of: choice == 1
	}           // end of main menu loop
	system("pause");
}
