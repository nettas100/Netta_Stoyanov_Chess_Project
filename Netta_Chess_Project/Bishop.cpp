#include "Bishop.h"
#include "Board.h"
#include <cmath>

// בנאי המאתחל רץ לפי צבע ומיקום 
Bishop::Bishop(bool color, int row, int col)
	: Piece(color, color ? 'B' : 'b', row, col)
{
}

Bishop::~Bishop()
{
}

// (בודקת אם התנועה של הרץ חוקית (באלכסון ובלי כלים שחוסמים בדרך
bool Bishop::isValidMove(int dstRow, int dstCol, Board* board)
{
	// רץ חייב לזוז באלכסון
	if (std::abs(dstRow - _row) != std::abs(dstCol - _col))
	{
		return false;
	}

	// בדיקת מסלול פנוי לאורך האלכסון
	int rowStep = (dstRow > _row) ? 1 : -1;
	int colStep = (dstCol > _col) ? 1 : -1;

	int r = _row + rowStep;
	int c = _col + colStep;

	while (r != dstRow && c != dstCol)
	{
		if (board->getPiece(r, c) != nullptr)
		{
			return false;
		}
		r += rowStep;
		c += colStep;
	}

	return true;
}
