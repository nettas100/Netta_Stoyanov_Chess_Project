#include "Queen.h"
#include "Board.h"
#include <cmath>
// בנאי המאתחל מלכה לפי צבע ומיקום 
Queen::Queen(bool color, int row, int col)
	: Piece(color, color ? 'Q' : 'q', row, col)
{
}
Queen::~Queen()
{
}
// (בודקת אם התנועה של המלכה חוקית (בקו ישר או באלכסון ובלי כלים שחוסמים בדרך
bool Queen::isValidMove(int dstRow, int dstCol, Board* board)
{
	int rowDiff = std::abs(dstRow - _row);
	int colDiff = std::abs(dstCol - _col);

	// מלכה חייבת לזוז בקו ישר (שורה או עמודה) או באלכסון
	if (_row != dstRow && _col != dstCol && rowDiff != colDiff)
	{
		return false;
	}

	// (חישוב כיוון הצעד בכל ציר (1, -1 או 0
	int rowStep = (dstRow > _row) ? 1 : ((dstRow < _row) ? -1 : 0);
	int colStep = (dstCol > _col) ? 1 : ((dstCol < _col) ? -1 : 0);

	// בדיקת מסלול פנוי עד למשבצת היעד
	int r = _row + rowStep;
	int c = _col + colStep;
	while (r != dstRow || c != dstCol)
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
