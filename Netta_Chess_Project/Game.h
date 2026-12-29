#pragma once
#include "Board.h"
#include "Pipe.h"
#include <string>

// מחלקה המנהלת את מהלך המשחק, התורות והתקשורת עם הממשק הגרפי
class Game
{
private:
	Board* _board;      // מצביע ללוח המשחק
	Pipe _pipe;         // צינור התקשורת מול הממשק הגרפי
	bool _isWhiteTurn;  //( שומר של מי התור כרגע (אמת = לבן, שקר = שחור

public:
	Game();
	~Game();

	// מתחילה ומריצה את לולאת המשחק המרכזית
	void run();

	// מטפלת במחרוזת מהלך מהממשק הגרפי ומחזירה מחרוזת קוד תוצאה
	std::string handleMove(std::string moveStr);

	// מחליפה את התור בין השחקן הלבן לשחקן השחור
	void switchTurn();
};
