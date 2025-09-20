#include <stdio.h>
#include <string.h>
#include <ctime>
#include <stdlib.h>

bool saveGamerInfo(const char* fileName) {
	FILE* file;
	fopen_s(&file, fileName, "w");
	if (!file) { return false; }
	fprintf_s(file, "Ivars Umbrasko\n");
	fprintf_s(file, "RTU DF, DDBI0 2.kurss\n");
	fclose(file);
	return true;
}

bool saveResult(const char* fileName, int x, int y) {
	FILE* file;
	fopen_s(&file, fileName, "w");
	if (!file) { return false; }
	if (x >= 0 && x <= 9 && y >= 0 && y <= 9) {
		char letter = 'A' + y;
		//char letter = 'A' + x;
		fprintf_s(file, "%c%d", letter, x);
		//fprintf_s(file, "%c%d", letter, y);
	}
	fclose(file);
	return true;
}

bool readField(const char* fileName, char field[10][10]) {
	FILE* file;
	fopen_s(&file, fileName, "r");
	if (!file) { return false; }
	for (int i = 0; i < 10; i++) {
		for (int j = 0; j < 10; j++) {
			char chr = fgetc(file);
			if (chr != '\n' && chr != '\r') {
				field[i][j] = chr;
			}
			else {
				j--;
				continue;
			}
		}
	}
	fclose(file);
	return true;
}

char getCell(const char field[10][10], int x, int y, char fig) {
	if (x >= 10 || x < 0 || y >= 10 || y < 0) {
		return 'E';
	}

	if (field[x][y] == '.') {
		return '.';
	}
	else if (field[x][y] == fig) {
		return '*';
	}
	else {
		return 'A';
	}
}

char getCell(const char field[10][10], int x, int y, int ofs, int dir, int fig) {
	if (x >= 10 || x < 0 || y >= 10 || y < 0 || dir < 0 || dir > 7) {
		return 'E';
	}
	int targetX = 0, targetY = 0;

	switch (dir) {
	case 0:
		targetX = x + ofs;
		targetY = y;
		break;
	case 1:
		targetX = x + ofs;
		targetY = y - ofs;
		break;
	case 2:
		targetX = x;
		targetY = y - ofs;
		break;
	case 3:
		targetX = x - ofs;
		targetY = y - ofs;
		break;
	case 4:
		targetX = x - ofs;
		targetY = y;
		break;
	case 5:
		targetX = x - ofs;
		targetY = y + ofs;
		break;
	case 6:
		targetX = x;
		targetY = y + ofs;
		break;
	case 7:
		targetX = x + ofs;
		targetY = y + ofs;
		break;
	}
	return getCell(field, targetX, targetY, fig);
}

bool checkForTemplate(const char field[10][10], int x, int y, int dir, const char* lTem, const char* rTem, char fig) {
	int opositeDir = (dir + 4) % 8;
	for (int ofs = 0; ofs < strlen(lTem); ofs++) {
		char expectedCh = lTem[ofs];
		char actualCh = getCell(field, x, y, ofs + 1, opositeDir, fig);

		if (expectedCh != actualCh) {
			return false;
		}
	}

	for (int ofs = 0; ofs < strlen(rTem); ofs++) {
		char expectedCh = rTem[ofs];
		char actualCh = getCell(field, x, y, ofs + 1, dir, fig);

		if (expectedCh != actualCh) {
			return false;
		}
	}
	return true;
}

bool checkForTemplate(const char field[10][10], int x, int y, const char* lTem, const char* rTem, char fig) {
	for (int dir = 0; dir < 8; dir++) {
		if (checkForTemplate(field, x, y, dir, lTem, rTem, fig)) {
			return true;
		}
	}
	return false;
}

bool searchForTemplate(const char field[10][10], const char* lTem, const char* rTem, char fig, int& x, int& y) {
	for (int i = 0; i < 10; i++) {
		for (int j = 0; j < 10; j++) {
			if (field[i][j] == '.') {
				if (checkForTemplate(field, i, j, lTem, rTem, fig)) {
					x = i;
					y = j;
					return true;
				}
			}
		}
	}
	return false;
}

bool search4(const char field[10][10], char fig, int& x, int& y) {
	const char* leftTemplates[] = { "****", "***", "**", "*", "" };
	const char* rightTemplates[] = { "", "*", "**", "***", "****" };
	const int numTemplates = 5;

	for (int i = 0; i < 10; i++) {
		for (int j = 0; j < 10; j++) {
			if (field[i][j] == '.') {

				for (int t = 0; t < numTemplates; t++) {
					const char* lTem = leftTemplates[t];
					const char* rTem = rightTemplates[t];
					if (searchForTemplate(field, lTem, rTem, fig, i, j)) {
						x = i;
						y = j;
						return true;
					}
				}
			}
		}
	}
	return false;
}

bool search3(const char field[10][10], char fig, int& x, int& y) {
	const char* leftTemplates[] = { "***","**","*", "" };
	const char* rightTemplates[] = { "", "*", "**", "***" };
	const int numTemplates = 4;

	for (int i = 0; i < 10; i++) {
		for (int j = 0; j < 10; j++) {
			if (field[i][j] == '.') {

				for (int t = 0; t < numTemplates; t++) {
					const char* lTem = leftTemplates[t];
					const char* rTem = rightTemplates[t];
					if (searchForTemplate(field, lTem, rTem, fig, i, j)) {
						x = i;
						y = j;
						return true;
					}
				}
			}
		}
	}
	return false;
}

bool search2(const char field[10][10], char fig, int& x, int& y) {
	const char* leftTemplates[] = { "**","*","" };
	const char* rightTemplates[] = { "","*","**" };
	const int numTemplates = 3;

	for (int i = 0; i < 10; i++) {
		for (int j = 0; j < 10; j++) {
			if (field[i][j] == '.') {

				for (int t = 0; t < numTemplates; t++) {
					const char* lTem = leftTemplates[t];
					const char* rTem = rightTemplates[t];
					if (searchForTemplate(field, lTem, rTem, fig, i, j)) {
						x = i;
						y = j;
						return true;
					}
				}
			}
		}
	}
	return false;
}

bool search1(const char field[10][10], char fig, int& x, int& y) {
	const char* leftTemplates[] = { "*","" };
	const char* rightTemplates[] = { "","*" };
	const int numTemplates = 2;
	for (int i = 0; i < 10; i++) {
		for (int j = 0; j < 10; j++) {
			for (int t = 0; t < numTemplates; t++) {
				const char* lTem = leftTemplates[t];
				const char* rTem = rightTemplates[t];
				if (searchForTemplate(field, lTem, rTem, fig, i, j)) {
					x = i;
					y = j;
					return true;
				}
			}
		}
	}
	return false;
}

bool searchR(const char field[10][10], char fig, int& x, int& y) {
	for (int i = 0; i < 10; i++) {
		for (int j = 0; j < 10; j++) {
			if (field[i][j] == '.') {
				x = i;
				y = j;
				return true;
			}
		}
	}
	return false;
}

bool makeFirstMove(const char field[10][10], int& x, int& y) {
	for (int i = 0; i < 10; i++) {
		for (int j = 0; j < 10; j++) {
			if (field[i][j] != '.') {
				return false;
			}
		}
	}
	x = rand() % 10;
	y = rand() % 10;
	return true;
}

int main(int argc, char* argv[])
{
	if (strcmp(argv[1], "INFO") == 0) {
		if (!saveGamerInfo(argv[3])) return 1;
		return 0;
	}
	char field[10][10];
	if (!readField(argv[2], field)) {
		return 1;
	}
	char figMy = argv[1][0], figAlien = figMy == 'X' ? '0' : 'X';
	srand((unsigned)time(NULL));
	int x = 0;
	int y = 0;

	if (
		!search4(field, figMy, x, y) &&
		!search4(field, figAlien, x, y) &&
		!search3(field, figAlien, x, y) &&
		!search3(field, figMy, x, y) &&
		!search2(field, figMy, x, y) &&
		!search1(field, figMy, x, y) &&
		!makeFirstMove(field, x, y) && 
		!searchR(field, figMy, x, y)
		)
	{
		return 1;
	}
	if (!saveResult(argv[3], x, y)) return 1;
	return 0;
}