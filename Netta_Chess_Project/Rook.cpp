#include "Rook.h"
#include "Board.h"

// בנאי המאתחל צריח לפי צבע ומיקום ('R' ללבן, 'r' לשחור)
Rook::Rook(bool color, int row, int col)
	: Piece(color, color ? 'R' : 'r', row, col)
{
}

Rook::~Rook()
{
}

// (בודקת אם התנועה של הצריח חוקית (בקו ישר ובלי כלים שחוסמים בדרך
bool Rook::isValidMove(int dstRow, int dstCol, Board* board)
{
	// צריח חייב להישאר באותה שורה או באותה עמודה
	if (_row != dstRow && _col != dstCol)
	{
		return false;
	}

	// (בדיקת מסלול פנוי בתנועה אופקית (באותה שורה
	if (_row == dstRow)
	{
		int step = (dstCol > _col) ? 1 : -1;
		for (int c = _col + step; c != dstCol; c += step)
		{
			if (board->getPiece(_row, c) != nullptr)
			{
				return false;
			}
		}
	}
	// (בדיקת מסלול פנוי בתנועה אנכית (באותה עמודה
	else
	{
		int step = (dstRow > _row) ? 1 : -1;
		for (int r = _row + step; r != dstRow; r += step)
		{
			if (board->getPiece(r, _col) != nullptr)
			{
				return false;
			}
		}
	}
	return true;
}
