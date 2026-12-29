#include "Pawn.h"
#include "Board.h"
#include <cmath>

// בנאי המאתחל רגלי לפי צבע ומיקום  
Pawn::Pawn(bool color, int row, int col)
	: Piece(color, color ? 'P' : 'p', row, col), _hasMoved(false)
{
}
Pawn::~Pawn()
{
}
// מעדכנת שהרגלי כבר זז כדי שלא יוכל לקפוץ שני צעדים שוב
void Pawn::setMoved()
{
	_hasMoved = true;
}
// (בודקת אם התנועה של הרגלי חוקית (צעד אחד, שני צעדים בהתחלה, או אכילה באלכסון
bool Pawn::isValidMove(int dstRow, int dstCol, Board* board)
{
	// (לבן עולה למעלה (-1), שחור יורד למטה (+1
	int direction = _color ? -1 : 1;
	int rowDiff = dstRow - _row;
	int colDiff = std::abs(dstCol - _col);
	Piece* dstPiece = board->getPiece(dstRow, dstCol);
	// (תנועה ישרה קדימה (באותה עמודה למשבצת ריקה
	if (colDiff == 0 && dstPiece == nullptr)
	{
		// צעד אחד קדימה
		if (rowDiff == direction)
			return true;
		// שני צעדים קדימה במהלך הראשון בלבד כשהדרך פנויה
		if (!_hasMoved && rowDiff == 2 * direction && board->getPiece(_row + direction, _col) == nullptr)
			return true;
	}
	// אכילה באלכסון (צעד אחד קדימה ואחד הצידה על כלי יריב)
	if (colDiff == 1 && rowDiff == direction && dstPiece != nullptr && dstPiece->getColor() != _color)
		return true;
	return false;
}
