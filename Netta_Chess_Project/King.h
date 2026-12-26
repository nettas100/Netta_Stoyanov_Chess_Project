#pragma once
#include "Piece.h"
#include <cmath>

// מחלקה המייצגת מלך שיורשת ממחלקת הכלי הכללי
class King : public Piece
{
public:
	King(bool color, int row, int col);
	virtual ~King();

	// בודקת שהמלך זז לכל היותר משבצת אחת לכל כיוון ושהוא באמת זז ממקומו
	virtual bool isValidMove(int dstRow, int dstCol, Board* board) override;
};
