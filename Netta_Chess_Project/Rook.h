#pragma once
#include "Piece.h"

// מחלקה המייצגת צריח שיורשת ממחלקת הכלי הכללי
class Rook : public Piece
{
public:
	Rook(bool color, int row, int col);
	virtual ~Rook();

	// בודקת אם הצריח יכול לזוז בקו ישר פנוי למשבצת היעד
	virtual bool isValidMove(int dstRow, int dstCol, Board* board) override;
};
