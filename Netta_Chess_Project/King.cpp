#include "King.h"
#include "Board.h"

// בנאי המאתחל מלך לפי צבע ומיקום ('K' ללבן, 'k' לשחור)
King::King(bool color, int row, int col)
	: Piece(color, color ? 'K' : 'k', row, col)
{
}

King::~King()
{
}

// (בודקת שהמלך זז משבצת אחת בלבד לכל כיוון (ואינו נשאר במקום
bool King::isValidMove(int dstRow, int dstCol, Board* board)
{
	int rowDiff = std::abs(dstRow - _row);
	int colDiff = std::abs(dstCol - _col);

	// מחזיר אמת אם המלך זז משבצת אחת לכל כיוון ולא נשאר באותו מקום
	return (rowDiff <= 1 && colDiff <= 1) && (rowDiff + colDiff > 0);
}
