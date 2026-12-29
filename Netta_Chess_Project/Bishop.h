#pragma once
#include "Piece.h"

// מחלקה המייצגת רץ שיורשת ממחלקת הכלי הכללי
class Bishop : public Piece
{
public:
	Bishop(bool color, int row, int col);
	virtual ~Bishop();

	// בודקת אם הרץ יכול לזוז באלכסון פנוי למשבצת היעד
	virtual bool isValidMove(int dstRow, int dstCol, Board* board) override;
};
