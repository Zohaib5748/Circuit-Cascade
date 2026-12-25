#define _CRT_SECURE_NO_WARNINGS      // must be the very first line
// ============================================================
// Circuit Cascade - Phase 3 (functions and files)
// Name: M.Zohaib Alam  
// Same game as Phase 2, rebuilt with functions.
// High scores are kept in highscores.txt.
// No global variables (constants only), no string/vector/classes.
// ============================================================
#include <iostream>
#include <iomanip>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <ctime>
using namespace std;

// ===== STARTER DATA (constants, tables) =====
const int ROWS = 8;
const int COLS = 8;
const int CELLS = ROWS * COLS;          // 64

const int STRAIGHT = 0;
const int CORNER = 1;
const int TEE = 2;
const int CROSS = 3;
const int SOURCE = 4;
const int BATTERY = 5;
const int TILE_TYPES = 6;
const char TILE_CODE[TILE_TYPES] = { 'I', 'L', 'T', 'X', 'S', 'B' };

const int DIRS = 4;
const int UP = 0, RIGHT = 1, DOWN = 2, LEFT = 3;
const int ROW_STEP[DIRS] = { -1, 0, 1, 0 };
const int COL_STEP[DIRS] = { 0, 1, 0, -1 };
const char DIR_LETTER[DIRS] = { 'U', 'R', 'D', 'L' };

const bool BASE_OPEN[TILE_TYPES][DIRS] = {
	{ true,  false, true,  false },   // STRAIGHT
	{ true,  true,  false, false },   // CORNER
	{ true,  true,  true,  false },   // TEE
	{ true,  true,  true,  true },   // CROSS
	{ true,  true,  true,  true },   // SOURCE
	{ true,  true,  true,  true }    // BATTERY
};

const int GEN_WEIGHT[4] = { 30, 35, 25, 10 };

const int MAX_STAGES = 10;
const int MAX_MULTIPLIER = 3;
const int POINTS_PER_TILE = 10;
const int POINTS_BATTERY = 100;
const int BONUS_PER_MOVE = 10;
const int START_TRIES = 500;

const int LEVELS = 3;
const char LEVEL_NAME[LEVELS][20] = { "First Spark", "Twin Cells", "Power Grid" };
const int LEVEL_MOVES[LEVELS] = { 25, 22, 20 };
const int LEVEL_TARGET[LEVELS] = { 400, 1000, 1800 };
const int LEVEL_HINTS[LEVELS] = { 3, 3, 2 };
const char LEVEL_LAYOUT[LEVELS][ROWS][COLS + 1] = {
	{ "????????", "????????", "????????", "S??????B", "????????", "????????", "????????", "????????" },
	{ "???????B", "????????", "????????", "????????", "S???????", "????????", "????????", "???????B" },
	{ "B??????B", "????????", "????????", "???S????", "????????", "????????", "????????", "???B????" }
};

const int MAX_SCORES = 5;
const int NAME_SIZE = 21;

const int LINE_SIZE = 200;
const int MAX_TOKENS = 6;
const int TOKEN_SIZE = 20;

const int DEV_TEST = 0;                 // 1 to 4 = test boards, 0 = normal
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

// ===== PHASE 3 CONSTANTS =====
const int MESSAGE_SIZE = 120;
const char HS_FILE[] = "highscores.txt";

// results of a level
const int RESULT_QUIT = 0, RESULT_WON = 1, RESULT_LOST = 2,
RESULT_INPUT_END = 3, RESULT_CONTINUE = 4;
// results of one command
const int CMD_FREE = 0, CMD_MOVE = 1, CMD_QUIT = 2, CMD_EOF = 3;

// colours (escape codes)
const int C_RESET = 0, C_YELLOW = 1, C_RED = 2, C_GREY = 3, C_WHITE = 4,
C_PURPLE = 5, C_BLUE = 6, C_GREEN = 7, C_CYAN = 8;
const char COL[9][12] = {
	"\033[0m", "\033[1;93m", "\033[1;91m", "\033[90m", "\033[97m",
	"\033[1;95m", "\033[1;96m", "\033[1;92m", "\033[1;36m"
};
const char DIR_WORD[DIRS][8] = { "above", "right", "below", "left" };

// ===== FUNCTION PROTOTYPES =====
// input
bool readLine(char line[]);
void trimSpaces(char text[]);
void toUpperText(char text[]);
bool parseInt(const char text[], int& value);
int  parseDirection(const char token[]);
int  splitTokens(const char line[], char tokens[][TOKEN_SIZE]);
bool isValidName(const char name[]);
bool readPlayerName(char name[]);
int  readMenuChoice(int low, int high);
// board and network
bool isInside(int r, int c);
bool opensToward(int type, int rot, int dir);
bool isConnected(const int type[][COLS], const int rot[][COLS], int r, int c, int dir);
void randomTile(int& type, int& rot);
void copyBoard(const int srcType[][COLS], const int srcRot[][COLS],
	int dstType[][COLS], int dstRot[][COLS]);
void fillBoard(int level, int type[][COLS], int rot[][COLS]);
void startLevel(int level, int type[][COLS], int rot[][COLS]);
int  countPowered(const int type[][COLS], const bool powered[][COLS], int& batteries);
int  findNetwork(const int type[][COLS], const int rot[][COLS], bool powered[][COLS], int& batteries);
// moves, scoring, hints
bool sameShape(int typeA, int rotA, int typeB, int rotB);
bool checkRotate(const int type[][COLS], int r, int c, char message[]);
bool checkSwap(const int type[][COLS], const int rot[][COLS], int r, int c, int dir, char message[]);
void doRotate(int rot[][COLS], int r, int c);
void doSwap(int type[][COLS], int rot[][COLS], int r, int c, int dir);
void appendNumber(char text[], int value);
void buildMoveMessage(char message[], bool isSwap, int r, int c, int dir);
void replacePowered(int type[][COLS], int rot[][COLS], const bool powered[][COLS]);
void printStageLine(int stage, int tiles, int multiplier, int batteries, int points);
int  resolveCascades(int type[][COLS], int rot[][COLS], int& score, int& bestStage);
bool applyTrial(const int type[][COLS], const int rot[][COLS], int r, int c, int kind,
	int tType[][COLS], int tRot[][COLS]);
void buildHintMessage(char message[], int r, int c, int kind, bool completes, int tiles);
bool findHint(const int type[][COLS], const int rot[][COLS], char message[]);
// screens
void showBanner();
void showHelp();
void showHowToPlay();
void printColumnNumbers();
void printArm(bool open, int colour, const char shape[]);
void printCellLine(const int type[][COLS], const int rot[][COLS], const bool powered[][COLS], int r, int c, int k);
void displayBoard(const int type[][COLS], const int rot[][COLS], const bool powered[][COLS]);
void displayScreen(int level, const char name[], int movesLeft, int score, int hintsLeft,
	const int type[][COLS], const int rot[][COLS], const bool powered[][COLS], const char message[]);
// high scores and file
bool addHighScore(char names[][NAME_SIZE], int scores[], int levels[], int& count, const char name[], int score, int level);
void showHighScores(const char names[][NAME_SIZE], const int scores[], const int levels[], int count);
bool readScoreFile(ifstream& in, char tName[][NAME_SIZE], int tScore[], int tLevel[], int& n);
void loadHighScores(char names[][NAME_SIZE], int scores[], int levels[], int& count);
void saveHighScores(const char names[][NAME_SIZE], const int scores[], const int levels[], int count);
// game
bool isCommand(const char token[], const char shortName[], const char longName[]);
int  commandRotate(int words, const char tokens[][TOKEN_SIZE], int type[][COLS], int rot[][COLS], char message[]);
int  commandSwap(int words, const char tokens[][TOKEN_SIZE], int type[][COLS], int rot[][COLS], char message[]);
int  commandQuit(char message[]);
int  handleCommand(const char line[], int type[][COLS], int rot[][COLS], int& hintsLeft,
	char message[], bool& redraw);
int  checkLevelEnd(int score, int target, int movesLeft, int movesUsed, int bestStage,
	int cascades, int& finalScore);
int  playLevel(int level, const char name[], int& finalScore);
void showMainMenu();
int  chooseLevel();
bool playOneLevel(const char name[], char hsName[][NAME_SIZE], int hsScore[], int hsLevel[], int& hsCount);
void runMainMenu(const char name[], char hsName[][NAME_SIZE], int hsScore[], int hsLevel[], int& hsCount);

int main()
{
	char playerName[NAME_SIZE];
	char hsName[MAX_SCORES][NAME_SIZE];
	int hsScore[MAX_SCORES];
	int hsLevel[MAX_SCORES];
	int hsCount = 0;

	system("");
	srand((unsigned)time(0));
	showBanner();
	loadHighScores(hsName, hsScore, hsLevel, hsCount);
	if (!readPlayerName(playerName))
		return 0;
	runMainMenu(playerName, hsName, hsScore, hsLevel, hsCount);
	system("pause");
}

// ===================== INPUT FUNCTIONS =====================

// receives the text. Returns false when the input has ended.
// A line that is too long is thrown away and gives an empty line.
bool readLine(char line[])
{
	if (!cin.getline(line, LINE_SIZE))
	{
		if (cin.eof())
			return false;
		cin.clear();
		cin.ignore(10000, '\n');
		line[0] = '\0';
	}
	return true;
}

// Remove spaces at both ends of a text.
void trimSpaces(char text[])
{
	int start = 0;
	int end = (int)strlen(text) - 1;
	while (text[start] == ' ')
		start++;
	while (end >= start && text[end] == ' ')
		end--;
	int len = end - start + 1;
	for (int i = 0; i < len; i++)
		text[i] = text[start + i];
	text[len] = '\0';
}

// Make every letter upper case.
void toUpperText(char text[])
{
	for (int i = 0; text[i] != '\0'; i++)
		if (text[i] >= 'a' && text[i] <= 'z')
			text[i] = (char)(text[i] - 'a' + 'A');
}

// Convert a text of digits into a number.
// Parameters: text = the digits, value = receives the number.
// Returns false if the text is empty or has a non-digit.
// More than 9 digits gives 999999 (always out of range).
bool parseInt(const char text[], int& value)
{
	int len = (int)strlen(text);
	if (len == 0)
		return false;
	int result = 0;
	for (int i = 0; i < len; i++)
	{
		if (text[i] < '0' || text[i] > '9')
			return false;
		if (len <= 9)
			result = result * 10 + (text[i] - '0');
	}
	value = (len <= 9) ? result : 999999;
	return true;
}

// Turn an upper case direction word into a direction number or -1 if it is not a direction.
int parseDirection(const char token[])
{
	if (strcmp(token, "U") == 0 || strcmp(token, "UP") == 0)
		return UP;
	if (strcmp(token, "R") == 0 || strcmp(token, "RIGHT") == 0)
		return RIGHT;
	if (strcmp(token, "D") == 0 || strcmp(token, "DOWN") == 0)
		return DOWN;
	if (strcmp(token, "L") == 0 || strcmp(token, "LEFT") == 0)
		return LEFT;
	return -1;
}

// Split a line into upper case words.
// line = the text, tokens = receives up to MAX_TOKENS words.
// Returns how many words the line has (words after MAX_TOKENS are counted, not stored).
int splitTokens(const char line[], char tokens[][TOKEN_SIZE])
{
	int count = 0;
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
			if (count < MAX_TOKENS && wl < TOKEN_SIZE - 1)
			{
				tokens[count][wl] = line[pos];
				wl++;
			}
			pos++;
		}
		if (count < MAX_TOKENS)
		{
			tokens[count][wl] = '\0';
			toUpperText(tokens[count]);
		}
		count++;
	}
	return count;
}

// Checks 1 to 20 characters, letters, digits or spaces, at least one letter.
bool isValidName(const char name[])
{
	int len = (int)strlen(name);
	if (len < 1 || len > NAME_SIZE - 1)
		return false;
	int letters = 0;
	for (int i = 0; i < len; i++)
	{
		char ch = name[i];
		if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z'))
			letters++;
		else if (!(ch >= '0' && ch <= '9') && ch != ' ')
			return false;
	}
	return letters >= 1;
}

// Ask for the player name until it is valid.
bool readPlayerName(char name[])
{
	char line[LINE_SIZE];
	while (true)
	{
		cout << "Enter your name: ";
		if (!readLine(line))
			return false;
		trimSpaces(line);
		if (isValidName(line))
		{
			strcpy(name, line);
			cout << "Welcome, " << name << "!\n";
			return true;
		}
		cout << "Invalid name. Use 1 to 20 letters, digits or spaces, with at least one letter.\n";
	}
}

// Ask for a menu number until it is valid and returns the number, or -1 if the input ended.
// low and high = the allowed range.
int readMenuChoice(int low, int high)
{
	char line[LINE_SIZE];
	while (true)
	{
		cout << "Choice: ";
		if (!readLine(line))
			return -1;
		trimSpaces(line);
		int value = 0;
		if (!parseInt(line, value))
			cout << "Please type a number.\n";
		else if (value < low || value > high)
			cout << "Please choose a number from " << low << " to " << high << ".\n";
		else
			return value;
	}
}

// ================= BOARD AND NETWORK FUNCTIONS =================

// Checks is the cell (r, c) on the board
bool isInside(int r, int c)
{
	return r >= 0 && r < ROWS && c >= 0 && c < COLS;
}

// Checks is a tile open toward a direction
// type, rot (0..3), dir (0 up, 1 right, 2 down, 3 left).
bool opensToward(int type, int rot, int dir)
{
	return BASE_OPEN[type][(dir - rot + 4) % 4];
}

// Are this cell and its neighbour in direction dir connected?
// Both must open toward each other. Returns false if the neighbour is off the board.
bool isConnected(const int type[][COLS], const int rot[][COLS], int r, int c, int dir)
{
	int nr = r + ROW_STEP[dir];
	int nc = c + COL_STEP[dir];
	if (!isInside(nr, nc))
		return false;
	return opensToward(type[r][c], rot[r][c], dir) && opensToward(type[nr][nc], rot[nr][nc], (dir + 2) % 4);
}

// Chooses a random tile type and a random rotation.
void randomTile(int& type, int& rot)
{
	int pick = rand() % 100;
	if (pick < GEN_WEIGHT[0])
		type = STRAIGHT;
	else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1])
		type = CORNER;
	else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1] + GEN_WEIGHT[2])
		type = TEE;
	else
		type = CROSS;
	rot = rand() % 4;
}

// Copy a board type and rotation arrays. src arrays are read, dst arrays are written.
void copyBoard(const int srcType[][COLS], const int srcRot[][COLS], int dstType[][COLS], int dstRot[][COLS])
{
	for (int r = 0; r < ROWS; r++)
		for (int c = 0; c < COLS; c++)
		{
			dstType[r][c] = srcType[r][c];
			dstRot[r][c] = srcRot[r][c];
		}
}

// Fill the board once from the layout (or from a test board when DEV_TEST is 1 to 4).
// level = 0..2, type/rot = the board to fill.
void fillBoard(int level, int type[][COLS], int rot[][COLS])
{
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
				randomTile(type[r][c], rot[r][c]);
		}
	}
}

// Build the start board. It is rebuilt while it contains a circuit (at most START_TRIES).
// level = 0..2, type/rot = receive the board.
void startLevel(int level, int type[][COLS], int rot[][COLS])
{
	bool powered[ROWS][COLS];
	int batteries = 0;
	int tries = 0;
	do
	{
		tries++;
		fillBoard(level, type, rot);
		findNetwork(type, rot, powered, batteries);
	} while (batteries > 0 && tries < START_TRIES);
}

// Count the powered wire tiles (not S, not B) and powered batteries.
// batteries = receives the powered batteries. Returns the powered wire tiles.
int countPowered(const int type[][COLS], const bool powered[][COLS], int& batteries)
{
	int tiles = 0;
	batteries = 0;
	for (int r = 0; r < ROWS; r++)
		for (int c = 0; c < COLS; c++)
			if (powered[r][c])
			{
				if (type[r][c] == BATTERY)
					batteries++;
				else if (type[r][c] != SOURCE)
					tiles++;
			}
	return tiles;
}

// Find every cell that receives energy from the source (queue search)
// type/rot = the board (read only), powered = receives the flags,
// batteries = receives the powered batteries. Returns the powered wire tiles
int findNetwork(const int type[][COLS], const int rot[][COLS], bool powered[][COLS], int& batteries)
{
	int queueR[CELLS], queueC[CELLS];
	int head = 0, tail = 0;
	for (int r = 0; r < ROWS; r++)
		for (int c = 0; c < COLS; c++)
		{
			powered[r][c] = false;
			if (type[r][c] == SOURCE)
			{
				powered[r][c] = true;            // mark when adding
				queueR[tail] = r;
				queueC[tail] = c;
				tail++;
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
			if (!isInside(nr, nc) || powered[nr][nc])
				continue;
			if (isConnected(type, rot, cr, cc, d))
			{
				powered[nr][nc] = true;
				queueR[tail] = nr;
				queueC[tail] = nc;
				tail++;
			}
		}
	}
	return countPowered(type, powered, batteries);
}

// ============ MOVES, SCORING AND HINT FUNCTIONS ============

// checks if two tiles have the same four open sides
bool sameShape(int typeA, int rotA, int typeB, int rotB)
{
	for (int d = 0; d < DIRS; d++)
		if (opensToward(typeA, rotA, d) != opensToward(typeB, rotB, d))
			return false;
	return true;
}

// checks whether the tile can be rotated or invalid
bool checkRotate(const int type[][COLS], int r, int c, char message[])
{
	if (!isInside(r, c))
	{
		strcpy(message, "Row and column must be 1 to 8.");
		return false;
	}
	if (type[r][c] == SOURCE || type[r][c] == BATTERY)
	{
		strcpy(message, "That tile is fixed and cannot be rotated.");
		return false;
	}
	if (type[r][c] == CROSS)
	{
		strcpy(message, "A cross looks the same in every direction, so rotating it does nothing.");
		return false;
	}
	return true;
}

// (r, c) 0-based, dir = direction of the neighbour
// message = receives the reason on failure or returns true if the swap is allowed
bool checkSwap(const int type[][COLS], const int rot[][COLS], int r, int c, int dir, char message[])
{
	int nr = r + ROW_STEP[dir];
	int nc = c + COL_STEP[dir];
	if (!isInside(r, c) || !isInside(nr, nc))
	{
		strcpy(message, "Both tiles must be on the board.");
		return false;
	}
	if (type[r][c] == SOURCE || type[r][c] == BATTERY ||
		type[nr][nc] == SOURCE || type[nr][nc] == BATTERY)
	{
		strcpy(message, "Fixed tiles (S and B) cannot be swapped.");
		return false;
	}
	if (sameShape(type[r][c], rot[r][c], type[nr][nc], rot[nr][nc]))
	{
		strcpy(message, "The two tiles are identical, so swapping them changes nothing.");
		return false;
	}
	return true;
}

// Turn a tile 45 deg clockwise, rot = rotations, (r, c) = the tile
void doRotate(int rot[][COLS], int r, int c)
{
	rot[r][c] = (rot[r][c] + 1) % 4;
}

// Exchange a tile with its neighbour
// (r, c) = the tile, dir = direction of the neighbour
void doSwap(int type[][COLS], int rot[][COLS], int r, int c, int dir)
{
	int nr = r + ROW_STEP[dir];
	int nc = c + COL_STEP[dir];
	int tmp = type[r][c];
	type[r][c] = type[nr][nc];
	type[nr][nc] = tmp;
	tmp = rot[r][c];
	rot[r][c] = rot[nr][nc];
	rot[nr][nc] = tmp;
}

// Add a non-negative number to the end of a text
// text = the text (must have room), value = the number
void appendNumber(char text[], int value)
{
	char digits[12];
	int n = 0;
	if (value == 0)
		digits[n++] = '0';
	while (value > 0)
	{
		digits[n++] = (char)('0' + value % 10);
		value = value / 10;
	}
	int len = (int)strlen(text);
	while (n > 0)
		text[len++] = digits[--n];
	text[len] = '\0';
}

// display the "ok. Rotated/Swapped .." message
// isSwap, (r, c), dir = swap direction (ignored for a rotate)
void buildMoveMessage(char message[], bool isSwap, int r, int c, int dir)
{
	strcpy(message, isSwap ? "OK. Swapped the tile at row " : "OK. Rotated the tile at row ");
	appendNumber(message, r + 1);
	strcat(message, ", column ");
	appendNumber(message, c + 1);
	if (isSwap)
	{
		strcat(message, " with the tile ");
		strcat(message, DIR_WORD[dir]);
	}
	strcat(message, ".");
}

// Replace every powered wire tile by a new random tile (S and B stay)
void replacePowered(int type[][COLS], int rot[][COLS], const bool powered[][COLS])
{
	for (int r = 0; r < ROWS; r++)
		for (int c = 0; c < COLS; c++)
			if (powered[r][c] && type[r][c] != SOURCE && type[r][c] != BATTERY)
				randomTile(type[r][c], rot[r][c]);
}

// Print the line of one stage
void printStageLine(int stage, int tiles, int multiplier, int batteries, int points)
{
	if (stage == 1)
		cout << "\n> " << COL[C_GREEN] << "CIRCUIT! Stage 1: ";
	else
		cout << "  " << COL[C_PURPLE] << "CASCADE! Stage " << stage << ": ";
	cout << tiles << " tiles x " << POINTS_PER_TILE << " x" << multiplier << " + "
		<< batteries << (batteries == 1 ? " battery" : " batteries")
		<< " x " << POINTS_BATTERY << " = " << points << " points" << COL[C_RESET] << "\n";
}

// The stage loop after an accepted move
// type/rot = the board (tiles get replaced), score and bestStage = updated
// Returns the number of stages or 0 = no circuit
int resolveCascades(int type[][COLS], int rot[][COLS], int& score, int& bestStage)
{
	bool powered[ROWS][COLS];
	int batteries = 0;
	int stage = 0;
	int tiles = findNetwork(type, rot, powered, batteries);
	while (batteries > 0 && stage < MAX_STAGES)
	{
		stage++;
		int multiplier = (stage < MAX_MULTIPLIER) ? stage : MAX_MULTIPLIER;
		int points = tiles * POINTS_PER_TILE * multiplier + batteries * POINTS_BATTERY;
		score = score + points;
		if (points > bestStage)
			bestStage = points;
		printStageLine(stage, tiles, multiplier, batteries, points);
		replacePowered(type, rot, powered);
		tiles = findNetwork(type, rot, powered, batteries);      // look again
	}
	return stage;
}

// Try one move on a COPY of the board
// kind 0 = rotate, 1 = swap right, 2 = swap down; tType/tRot = the copy
// Returns false if the move is not legal
bool applyTrial(const int type[][COLS], const int rot[][COLS], int r, int c, int kind, int tType[][COLS], int tRot[][COLS])
{
	char ignored[MESSAGE_SIZE];
	copyBoard(type, rot, tType, tRot);
	if (kind == 0)
	{
		if (!checkRotate(type, r, c, ignored))
			return false;
		doRotate(tRot, r, c);
		return true;
	}
	int dir = (kind == 1) ? RIGHT : DOWN;
	if (!checkSwap(type, rot, r, c, dir, ignored))
		return false;
	doSwap(tType, tRot, r, c, dir);
	return true;
}

// Build the hint text
void buildHintMessage(char message[], int r, int c, int kind, bool completes, int tiles)
{
	strcpy(message, "Hint: ");
	strcat(message, (kind == 0) ? "R " : "S ");
	appendNumber(message, r + 1);
	strcat(message, " ");
	appendNumber(message, c + 1);
	if (kind == 1)
		strcat(message, " R");
	if (kind == 2)
		strcat(message, " D");
	if (completes)
		strcat(message, " completes a circuit.");
	else
	{
		strcat(message, " grows the powered network to ");
		appendNumber(message, tiles);
		strcat(message, " tiles.");
	}
}

// Search for a hint on copies of the board (the real board never changes)
// Order: rows, columns, then rotate, swap right, swap down
// Returns true if a helpful move was found. message receives the hint text
bool findHint(const int type[][COLS], const int rot[][COLS], char message[])
{
	int tType[ROWS][COLS], tRot[ROWS][COLS];
	bool tPow[ROWS][COLS];
	int batteries = 0;
	int bestTiles = findNetwork(type, rot, tPow, batteries);
	int bestR = 0, bestC = 0, bestKind = -1;

	for (int r = 0; r < ROWS; r++)
		for (int c = 0; c < COLS; c++)
			for (int kind = 0; kind < 3; kind++)
			{
				if (!applyTrial(type, rot, r, c, kind, tType, tRot))
					continue;
				int tiles = findNetwork(tType, tRot, tPow, batteries);
				if (batteries > 0)                       // first circuit wins at once
				{
					buildHintMessage(message, r, c, kind, true, tiles);
					return true;
				}
				if (tiles > bestTiles)                   // strictly more: keeps the first best
				{
					bestTiles = tiles;
					bestR = r;
					bestC = c;
					bestKind = kind;
				}
			}

	if (bestKind == -1)
	{
		strcpy(message, "Hint: no single move helps. Try to build a path toward a battery.");
		return false;
	}
	buildHintMessage(message, bestR, bestC, bestKind, false, bestTiles);
	return true;
}

// ======================= SCREEN FUNCTIONS =======================

// Print the title banner.
void showBanner()
{
	cout << "============================================================\n";
	cout << "   C I R C U I T   C A S C A D E\n";
	cout << "   Connect the source to the batteries. Trigger cascades.\n";
	cout << "============================================================\n";
}

// Print the command list and the symbols.
void showHelp()
{
	cout << "\nCOMMANDS\n";
	cout << "  R row col          rotate a tile a quarter turn clockwise (1 move)\n";
	cout << "  S row col U/D/L/R  swap a tile with its neighbour (1 move)\n";
	cout << "  H                  hint (free, limited per level)\n";
	cout << "  HELP               this list (free)\n";
	cout << "  Q                  quit the level (free)\n";
	cout << "SYMBOLS: S source, B battery, * powered wire, | - straight, + corner/T/cross\n";
}

// Print the rules of the game.
void showHowToPlay()
{
	cout << "\nHOW TO PLAY\n";
	cout << "Energy flows from the source S along wires. Rotate and swap tiles to\n";
	cout << "build a path from S to a battery B. Two tiles connect only if BOTH have\n";
	cout << "an arm on the side they share.\n";
	cout << "When a battery is powered you complete a circuit: the powered wires are\n";
	cout << "scored and replaced by new random tiles. If those new tiles form another\n";
	cout << "circuit, you get a cascade with a bigger multiplier (x1, x2, then x3).\n";
	cout << "Stage points = powered wire tiles x 10 x multiplier + 100 per battery.\n";
	cout << "Reach the target score before your moves run out.\n";
	cout << "Commands: R row col | S row col U/D/L/R | H hint | HELP | Q quit\n";
}

// Print the column numbers line above or below the board.
void printColumnNumbers()
{
	cout << "    ";
	for (int c = 0; c < COLS; c++)
		cout << "  " << COL[C_CYAN] << c + 1 << COL[C_RESET] << "  ";
	cout << "\n";
}

// Print one arm of a tile (coloured) or spaces if the side is closed.
// open = is there an arm, colour = colour index, shape = "|" or "--".
void printArm(bool open, int colour, const char shape[])
{
	if (open)
		cout << COL[colour] << shape << COL[C_RESET];
	else
		for (int i = 0; shape[i] != '\0'; i++)
			cout << ' ';
}

// Print one of the 3 text lines (k = 0, 1, 2) of the cell (r, c): 5 characters.
void printCellLine(const int type[][COLS], const int rot[][COLS], const bool powered[][COLS],
	int r, int c, int k)
{
	bool open[DIRS];
	int armColour[DIRS];
	for (int d = 0; d < DIRS; d++)
	{
		open[d] = opensToward(type[r][c], rot[r][c], d);
		armColour[d] = C_RESET;
		if (open[d])
		{
			bool conn = isConnected(type, rot, r, c, d);
			if (powered[r][c])
				armColour[d] = conn ? C_YELLOW : C_RED;
			else
				armColour[d] = conn ? C_WHITE : C_GREY;
		}
	}

	if (k == 0)
	{
		cout << "  ";
		printArm(open[UP], armColour[UP], "|");
		cout << "  ";
	}
	else if (k == 2)
	{
		cout << "  ";
		printArm(open[DOWN], armColour[DOWN], "|");
		cout << "  ";
	}
	else
	{
		char sym;
		int symColour;
		if (type[r][c] == SOURCE)
		{
			sym = 'S';
			symColour = C_PURPLE;
		}
		else if (type[r][c] == BATTERY)
		{
			sym = 'B';
			symColour = powered[r][c] ? C_GREEN : C_BLUE;
		}
		else if (powered[r][c])
		{
			sym = '*';
			symColour = C_YELLOW;
		}
		else
		{
			if (type[r][c] == STRAIGHT)
				sym = (rot[r][c] % 2 == 0) ? '|' : '-';
			else
				sym = '+';
			symColour = C_WHITE;
		}
		printArm(open[LEFT], armColour[LEFT], "--");
		cout << COL[symColour] << sym << COL[C_RESET];
		printArm(open[RIGHT], armColour[RIGHT], "--");
	}
}

// Draw the 8 by 8 board with row and column numbers.
void displayBoard(const int type[][COLS], const int rot[][COLS], const bool powered[][COLS])
{
	printColumnNumbers();
	for (int r = 0; r < ROWS; r++)
	{
		for (int k = 0; k < 3; k++)
		{
			if (k == 1)
				cout << COL[C_CYAN] << setw(2) << r + 1 << COL[C_RESET] << "  ";
			else
				cout << "    ";
			for (int c = 0; c < COLS; c++)
				printCellLine(type, rot, powered, r, c, k);
			if (k == 1)
				cout << "  " << COL[C_CYAN] << r + 1 << COL[C_RESET];
			cout << "\n";
		}
	}
	printColumnNumbers();
}

// Draw the whole level screen: header, board, message and command reminder.
void displayScreen(int level, const char name[], int movesLeft, int score, int hintsLeft,
	const int type[][COLS], const int rot[][COLS], const bool powered[][COLS],
	const char message[])
{
	cout << "\n============================================================\n";
	cout << " LEVEL " << level + 1 << ": " << LEVEL_NAME[level] << "    Player: " << name << "\n";
	cout << " Moves left: " << movesLeft << "/" << LEVEL_MOVES[level]
		<< "   Score: " << score << " / " << LEVEL_TARGET[level]
		<< "   Hints: " << hintsLeft << "\n";
	cout << "============================================================\n";
	displayBoard(type, rot, powered);
	cout << message << "\n";
	cout << "Commands: R row col | S row col U/D/L/R | H = hint | HELP | Q = quit\n";
}

// ================== HIGH SCORES AND FILE ==================

// Insert a score into the sorted table (highest first, after equal scores).
// the three table arrays and count, plus the new entry.
// Returns false if the table is full and the score is lower than all entries.
bool addHighScore(char names[][NAME_SIZE], int scores[], int levels[], int& count,
	const char name[], int score, int level)
{
	int pos = count;
	while (pos > 0 && scores[pos - 1] < score)
		pos--;
	if (pos >= MAX_SCORES)
		return false;

	int last = (count < MAX_SCORES) ? count : MAX_SCORES - 1;
	for (int i = last; i > pos; i--)
	{
		strcpy(names[i], names[i - 1]);
		scores[i] = scores[i - 1];
		levels[i] = levels[i - 1];
	}
	strcpy(names[pos], name);
	scores[pos] = score;
	levels[pos] = level;
	if (count < MAX_SCORES)
		count++;
	return true;
}

// Print the high-score table including rank, name, score, level
void showHighScores(const char names[][NAME_SIZE], const int scores[], const int levels[], int count)
{
	cout << "\nHIGH SCORES\n";
	if (count == 0)
	{
		cout << "No levels completed yet.\n";
		return;
	}
	for (int i = 0; i < count; i++)
		cout << (i + 1) << ". " << names[i] << "  " << scores[i]
		<< "  (level " << levels[i] << ")\n";
}

// Read and check the whole score file into TEMPORARY arrays
// tName/tScore/tLevel = temporary table, n = entries read
// Returns false at the first thing that is wrong
bool readScoreFile(ifstream& in, char tName[][NAME_SIZE], int tScore[], int tLevel[], int& n)
{
	n = 0;
	in >> n;
	if (in.fail() || n < 0 || n > MAX_SCORES)
		return false;
	in.ignore(1000, '\n');                          // rest of the count line
	for (int i = 0; i < n; i++)
	{
		in.getline(tName[i], NAME_SIZE);
		if (in.fail() || !isValidName(tName[i]))
			return false;
		in >> tScore[i] >> tLevel[i];
		if (in.fail() || tScore[i] < 0 || tLevel[i] < 1 || tLevel[i] > LEVELS)
			return false;
		in.ignore(1000, '\n');
	}
	return true;
}

// Load highscores.txt
void loadHighScores(char names[][NAME_SIZE], int scores[], int levels[], int& count)
{
	char tName[MAX_SCORES][NAME_SIZE];
	int tScore[MAX_SCORES], tLevel[MAX_SCORES];
	int n = 0;

	count = 0;
	ifstream in(HS_FILE);
	if (!in)
		return;
	if (!readScoreFile(in, tName, tScore, tLevel, n))
	{
		cout << "Warning: highscores.txt is damaged. Starting with an empty high-score table.\n";
		return;
	}
	for (int i = 0; i < n; i++)
		addHighScore(names, scores, levels, count, tName[i], tScore[i], tLevel[i]);
}

// Save the whole table: the count, then two lines per entry.
void saveHighScores(const char names[][NAME_SIZE], const int scores[], const int levels[], int count)
{
	ofstream out(HS_FILE);
	if (!out)
		return;
	out << count << "\n";
	for (int i = 0; i < count; i++)
		out << names[i] << "\n" << scores[i] << " " << levels[i] << "\n";
}

// ======================= GAME FUNCTIONS =======================

// checks does a typed word match a command
bool isCommand(const char token[], const char shortName[], const char longName[])
{
	return strcmp(token, shortName) == 0 || strcmp(token, longName) == 0;
}

// words = how many words were typed, tokens = the words.
// Returns CMD_MOVE if the rotate was done, otherwise CMD_FREE
int commandRotate(int words, const char tokens[][TOKEN_SIZE], int type[][COLS], int rot[][COLS], char message[])
{
	int r = 0, c = 0;
	if (words != 3 || !parseInt(tokens[1], r) || !parseInt(tokens[2], c))
	{
		strcpy(message, "Usage: R row col");
		return CMD_FREE;
	}
	r--;                                            // typed 1..8, stored 0..7
	c--;
	if (!checkRotate(type, r, c, message))
		return CMD_FREE;
	doRotate(rot, r, c);
	buildMoveMessage(message, false, r, c, 0);
	return CMD_MOVE;
}

// The S command
// Returns CMD_MOVE if the swap was done, otherwise CMD_FREE.
int commandSwap(int words, const char tokens[][TOKEN_SIZE], int type[][COLS], int rot[][COLS], char message[])
{
	int r = 0, c = 0, dir = -1;
	if (words == 4)
		dir = parseDirection(tokens[3]);
	if (words != 4 || !parseInt(tokens[1], r) || !parseInt(tokens[2], c) || dir == -1)
	{
		strcpy(message, "Usage: S row col U/D/L/R");
		return CMD_FREE;
	}
	r--;
	c--;
	if (!checkSwap(type, rot, r, c, dir, message))
		return CMD_FREE;
	doSwap(type, rot, r, c, dir);
	buildMoveMessage(message, true, r, c, dir);
	return CMD_MOVE;
}

// The Q command: ask Y/N.
// Returns CMD_QUIT for Y/YES, CMD_EOF if the input ended otherwise CMD_FREE.
int commandQuit(char message[])
{
	char answer[LINE_SIZE];
	cout << "Quit this level? Your score will not be saved. (Y/N): ";
	if (!readLine(answer))
		return CMD_EOF;
	trimSpaces(answer);
	toUpperText(answer);
	if (strcmp(answer, "Y") == 0 || strcmp(answer, "YES") == 0)
	{
		cout << "Level quit. Back to the main menu.\n";
		return CMD_QUIT;
	}
	strcpy(message, "OK. Back to the game.");
	return CMD_FREE;
}

// Check and carry out one typed command.
// line = the typed line, type/rot = board, hintsLeft = may go down,
// message = text for the screen, redraw = set false when the screen must not be redrawn.
// Returns CMD_MOVE (accepted move), CMD_FREE, CMD_QUIT or CMD_EOF.
int handleCommand(const char line[], int type[][COLS], int rot[][COLS], int& hintsLeft,
	char message[], bool& redraw)
{
	char tokens[MAX_TOKENS][TOKEN_SIZE];
	int words = splitTokens(line, tokens);

	if (words == 0)
		strcpy(message, "Type a command. HELP shows the list.");
	else if (isCommand(tokens[0], "R", "ROTATE"))
		return commandRotate(words, tokens, type, rot, message);
	else if (isCommand(tokens[0], "S", "SWAP"))
		return commandSwap(words, tokens, type, rot, message);
	else if (isCommand(tokens[0], "H", "HINT"))
	{
		if (hintsLeft == 0)
			strcpy(message, "No hints left in this level.");
		else
		{
			hintsLeft--;
			findHint(type, rot, message);
		}
	}
	else if (strcmp(tokens[0], "HELP") == 0)
	{
		showHelp();
		redraw = false;                             // keep the help text on screen
	}
	else if (isCommand(tokens[0], "Q", "QUIT"))
		return commandQuit(message);
	else
		strcpy(message, "Unknown command. Type HELP for the list.");
	return CMD_FREE;
}

// Win check first, then loss check. Prints the summary.
// the level numbers, finalScore = receives the score (with bonus on a win).
// Returns RESULT_WON, RESULT_LOST or RESULT_CONTINUE.
int checkLevelEnd(int score, int target, int movesLeft, int movesUsed, int bestStage,
	int cascades, int& finalScore)
{
	finalScore = score;
	if (score >= target)
	{
		int bonus = movesLeft * BONUS_PER_MOVE;
		finalScore = score + bonus;
		cout << "\n*** LEVEL COMPLETE! ***\n";
		cout << "Score " << score << " + bonus " << bonus << " (" << movesLeft
			<< " moves left x " << BONUS_PER_MOVE << ") = " << finalScore << "\n";
		cout << "Moves used: " << movesUsed << "   Best stage: " << bestStage
			<< " points   Cascades: " << cascades << "\n";
		return RESULT_WON;
	}
	if (movesLeft == 0)
	{
		cout << "\n*** OUT OF MOVES ***\n";
		cout << "Final score " << score << ", target " << target << ".\n";
		return RESULT_LOST;
	}
	return RESULT_CONTINUE;
}

// Play one level.
// level = 0..2, name = player, finalScore = receives the score.
// Returns RESULT_QUIT, RESULT_WON, RESULT_LOST or RESULT_INPUT_END.
int playLevel(int level, const char name[], int& finalScore)
{
	int type[ROWS][COLS], rot[ROWS][COLS];
	bool powered[ROWS][COLS];
	int movesLeft = LEVEL_MOVES[level], movesUsed = 0, hintsLeft = LEVEL_HINTS[level];
	int score = 0, bestStage = 0, cascades = 0, batteries = 0;
	bool redraw = true;
	char message[MESSAGE_SIZE], line[LINE_SIZE];

	finalScore = 0;
	strcpy(message, "OK. Build a path from S to a battery B.");
	startLevel(level, type, rot);

	while (true)
	{
		findNetwork(type, rot, powered, batteries);
		if (redraw)
			displayScreen(level, name, movesLeft, score, hintsLeft, type, rot, powered, message);
		redraw = true;

		cout << "> ";
		if (!readLine(line))
			return RESULT_INPUT_END;
		int outcome = handleCommand(line, type, rot, hintsLeft, message, redraw);
		if (outcome == CMD_EOF)
			return RESULT_INPUT_END;
		if (outcome == CMD_QUIT)
			return RESULT_QUIT;
		if (outcome == CMD_MOVE)
		{
			movesLeft--;
			movesUsed++;
			int stages = resolveCascades(type, rot, score, bestStage);
			if (stages == 0)
				strcat(message, " No circuit yet.");
			if (stages >= 2)
				cascades++;
			int result = checkLevelEnd(score, LEVEL_TARGET[level], movesLeft, movesUsed,
				bestStage, cascades, finalScore);
			if (result != RESULT_CONTINUE)
				return result;
		}
	}
}

// Print the main menu.
void showMainMenu()
{
	cout << "\nMAIN MENU\n";
	cout << "  1 Play a level\n  2 How to play\n  3 High scores\n  0 Exit\n";
}

// Show the level menu and read the choice.
// Returns 0 (back), 1 to LEVELS, or -1 if the input ended.
int chooseLevel()
{
	cout << "\nCHOOSE A LEVEL\n";
	for (int i = 0; i < LEVELS; i++)
		cout << "  " << (i + 1) << " " << left << setw(12) << LEVEL_NAME[i]
		<< " moves " << setw(3) << LEVEL_MOVES[i]
		<< " target " << setw(5) << LEVEL_TARGET[i]
		<< " hints " << LEVEL_HINTS[i] << "\n";
	cout << right << "  0 Back\n";
	return readMenuChoice(0, LEVELS);
}

// Choose and play one level, then record a win in the table and the file.
// Returns false if the input ended.
bool playOneLevel(const char name[], char hsName[][NAME_SIZE], int hsScore[], int hsLevel[], int& hsCount)
{
	int choice = chooseLevel();
	if (choice == -1)
		return false;
	if (choice == 0)
		return true;

	int finalScore = 0;
	int result = playLevel(choice - 1, name, finalScore);
	if (result == RESULT_INPUT_END)
		return false;
	if (result == RESULT_WON)
	{
		if (addHighScore(hsName, hsScore, hsLevel, hsCount, name, finalScore, choice))
		{
			saveHighScores(hsName, hsScore, hsLevel, hsCount);
			cout << "Your score is in the high-score table!\n";
		}
		else
			cout << "Your score did not make the high-score table.\n";
	}
	return true;
}

// The main menu loop. Ends on Exit or when the input ends.
void runMainMenu(const char name[], char hsName[][NAME_SIZE], int hsScore[], int hsLevel[], int& hsCount)
{
	while (true)
	{
		showMainMenu();
		int choice = readMenuChoice(0, 3);
		if (choice == -1)
			return;
		if (choice == 0)
		{
			cout << "Goodbye!\n";
			return;
		}
		if (choice == 2)
			showHowToPlay();
		else if (choice == 3)
			showHighScores(hsName, hsScore, hsLevel, hsCount);
		else if (!playOneLevel(name, hsName, hsScore, hsLevel, hsCount))
			return;
	}
}
