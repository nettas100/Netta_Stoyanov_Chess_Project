#pragma once
#include "Piece.h"

// מחלקה המייצגת רגלי שיורשת ממחלקת הכלי הכללי
class Pawn : public Piece
{
private:
	bool _hasMoved; // שומר האם הרגלי כבר ביצע מהלך ראשון

public:
	Pawn(bool color, int row, int col);
	virtual ~Pawn();

	// בודקת אם התנועה של הרגלי חוקית
	virtual bool isValidMove(int dstRow, int dstCol, Board* board) override;

	// מעדכנת שהרגלי כבר זז
	void setMoved();
};
