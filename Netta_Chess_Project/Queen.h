#pragma once
#include "Piece.h"

// מחלקה המייצגת מלכה שיורשת ממחלקת הכלי הכללי
class Queen : public Piece
{
public:
	Queen(bool color, int row, int col);
	virtual ~Queen();

	// בודקת אם המלכה יכולה לזוז בקו ישר או באלכסון פנוי למשבצת היעד
	virtual bool isValidMove(int dstRow, int dstCol, Board* board) override;
};
