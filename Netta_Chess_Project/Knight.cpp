#include "Knight.h"
#include "Board.h"
#include <cmath>

// בנאי המאתחל פרש לפי צבע ומיקום 
Knight::Knight(bool color, int row, int col)
	: Piece(color, color ? 'N' : 'n', row, col)
{
}

Knight::~Knight()
{
}

// (בודקת אם התנועה של הפרש חוקית (צורת ר: 2 משבצות בכיוון אחד ו-1 בכיוון המאונך
bool Knight::isValidMove(int dstRow, int dstCol, Board* board)
{
	int rowDiff = std::abs(dstRow - _row);
	int colDiff = std::abs(dstCol - _col);

	// פרש מדלג מעל כלים ולכן בודקים רק את הפרש השורות והעמודות
	return (rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2);
}
