#pragma once
#include "Piece.h"

// מחלקה המייצגת פרש שיורשת ממחלקת הכלי הכללי
class Knight : public Piece
{
public:
	Knight(bool color, int row, int col);
	virtual ~Knight();

	// בודקת אם הפרש יכול לזוז בצורת ר למשבצת היעד
	virtual bool isValidMove(int dstRow, int dstCol, Board* board) override;
};