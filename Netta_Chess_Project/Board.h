#pragma once
#include <string>
#include "Piece.h"
#include "King.h"

// מחלקה המייצגת את לוח המשחק ומנהלת את הכלים, חוקיות המהלכים ובדיקות שח
class Board
{
private:
	Piece* _grid[8][8]; // מערך דו ממדי המייצג את 64 משבצות הלוח
	King* _whiteKing;   // מצביע למלך הלבן לצורך בדיקת שח
	King* _blackKing;   // מצביע למלך השחור לצורך בדיקת שח

public:
	Board();
	~Board();

	// מאתחלת את הלוח לפי מחרוזת של 64 תווים
	void initBoard(std::string boardStr);

	// מחזירה את הכלי שנמצא במשבצת הזו ואם אין כלי לא מחזירה כלום
	Piece* getPiece(int row, int col);

	// מזיזה כלי ממשבצת המקור למשבצת היעד על הלוח
	int movePiece(int srcRow, int srcCol, int dstRow, int dstCol);

	// בודקת אם המהלך חוקי ומחזירה מספר בין 0 ל-8 לפי תוצאת הבדיקה
	int isMoveValid(int srcRow, int srcCol, int dstRow, int dstCol, bool turn);

	//בודקת האם המלך בצבע הנתון נמצא תחת איום כלומר שח 
	bool isCheck(bool color);

	// מחזירה מחרוזת המייצגת את מצב הלוח הנוכחי
	std::string getBoardString();
};
