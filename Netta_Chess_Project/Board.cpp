#include "Board.h"
#include "Rook.h"
#include "Bishop.h"
#include "Knight.h"
#include "Queen.h"
#include "Pawn.h"

// בנאי שמאתחל לוח ריק ומאפס את המצביעים לשני המלכים
Board::Board() : _whiteKing(nullptr), _blackKing(nullptr)
{
	for (int r = 0; r < 8; r++)
	{
		for (int c = 0; c < 8; c++)
		{
			_grid[r][c] = nullptr;
		}
	}
}

// מפרק המשחרר את הזיכרון של כל הכלים שעל הלוח
Board::~Board()
{
	for (int r = 0; r < 8; r++)
	{
		for (int c = 0; c < 8; c++)
		{
			delete _grid[r][c];
			_grid[r][c] = nullptr;
		}
	}
}

// מאתחלת את הלוח לפי מחרוזת של 64 תווים ויוצרת את הכלים המתאימים
void Board::initBoard(std::string boardStr)
{
	// ניקוי כלים קודמים אם היו על הלוח
	for (int r = 0; r < 8; r++)
	{
		for (int c = 0; c < 8; c++)
		{
			delete _grid[r][c];
			_grid[r][c] = nullptr;
		}
	}
	_whiteKing = nullptr;
	_blackKing = nullptr;

	// (מעבר על 64 התווים במחרוזת ויצירת הכלים (אות גדולה = לבן, קטנה = שחור
	for (int i = 0; i < 64 && i < (int)boardStr.length(); i++)
	{
		int row = i / 8;
		int col = i % 8;
		char ch = boardStr[i];

		if (ch == 'R')
		{
			_grid[row][col] = new Rook(true, row, col);
		}
		else if (ch == 'r')
		{
			_grid[row][col] = new Rook(false, row, col);
		}
		else if (ch == 'N')
		{
			_grid[row][col] = new Knight(true, row, col);
		}
		else if (ch == 'n')
		{
			_grid[row][col] = new Knight(false, row, col);
		}
		else if (ch == 'B')
		{
			_grid[row][col] = new Bishop(true, row, col);
		}
		else if (ch == 'b')
		{
			_grid[row][col] = new Bishop(false, row, col);
		}
		else if (ch == 'Q')
		{
			_grid[row][col] = new Queen(true, row, col);
		}
		else if (ch == 'q')
		{
			_grid[row][col] = new Queen(false, row, col);
		}
		else if (ch == 'P')
		{
			_grid[row][col] = new Pawn(true, row, col);
		}
		else if (ch == 'p')
		{
			_grid[row][col] = new Pawn(false, row, col);
		}
		else if (ch == 'K')
		{
			_whiteKing = new King(true, row, col);
			_grid[row][col] = _whiteKing;
		}
		else if (ch == 'k')
		{
			_blackKing = new King(false, row, col);
			_grid[row][col] = _blackKing;
		}
	}
}

// (מחזירה את הכלי שנמצא במשבצת הזו (או כלום אם אין שם כלי / מחוץ ללוח
Piece* Board::getPiece(int row, int col)
{
	if (row < 0 || row >= 8 || col < 0 || col >= 8)
	{
		return nullptr;
	}
	return _grid[row][col];
}

// מבצעת בפועל הזזת כלי על הלוח ומעדכנת את מיקומו
int Board::movePiece(int srcRow, int srcCol, int dstRow, int dstCol)
{
	Piece* movingPiece = _grid[srcRow][srcCol];

	// אם יש כלי יריב במשבצת היעד, מוחקים אותו
	if (_grid[dstRow][dstCol] != nullptr)
	{
		delete _grid[dstRow][dstCol];
	}

	_grid[dstRow][dstCol] = movingPiece;
	_grid[srcRow][srcCol] = nullptr;
	movingPiece->setPosition(dstRow, dstCol);

	// אם הכלי שזז הוא רגלי, מעדכנים שכבר ביצע מהלך ראשון
	Pawn* pawn = dynamic_cast<Pawn*>(movingPiece);
	if (pawn != nullptr)
	{
		pawn->setMoved();
	}

	// בדיקה האם המהלך גרם לשח על המלך של היריב
	bool opponentColor = !movingPiece->getColor();
	if (isCheck(opponentColor))
	{
		return 1; // מהלך חוקי שגרם לשח
	}

	return 0; // מהלך חוקי רגיל
}

// (בודקת את כל תנאי החוקיות של המהלך ומחזירה קוד תוצאה (0-7
int Board::isMoveValid(int srcRow, int srcCol, int dstRow, int dstCol, bool turn)
{
	// (קוד 5: בדיקה שהקואורדינטות בתוך גבולות הלוח (0 עד 7
	if (srcRow < 0 || srcRow >= 8 || srcCol < 0 || srcCol >= 8 ||
		dstRow < 0 || dstRow >= 8 || dstCol < 0 || dstCol >= 8)
	{
		return 5;
	}

	// קוד 7: משבצת המקור ומשבצת היעד זהות
	if (srcRow == dstRow && srcCol == dstCol)
	{
		return 7;
	}

	Piece* srcPiece = _grid[srcRow][srcCol];

	// קוד 2: אין כלי במשבצת המקור או שהכלי שייך ליריב
	if (srcPiece == nullptr || srcPiece->getColor() != turn)
	{
		return 2;
	}

	Piece* dstPiece = _grid[dstRow][dstCol];

	// קוד 3: במשבצת היעד כבר נמצא כלי של השחקן הנוכחי
	if (dstPiece != nullptr && dstPiece->getColor() == turn)
	{
		return 3;
	}

	// קוד 6: התנועה אינה חוקית לפי כללי הכלי הספציפי
	if (!srcPiece->isValidMove(dstRow, dstCol, this))
	{
		return 6;
	}

	// קוד 4: מזיזים את הכלי לרגע כדי לבדוק אם המלך שלנו נחשף לשח
	_grid[dstRow][dstCol] = srcPiece;
	_grid[srcRow][srcCol] = nullptr;
	srcPiece->setPosition(dstRow, dstCol);

	bool selfCheck = isCheck(turn);

	// החזרת המצב לקדמותו אחרי הבדיקה
	_grid[srcRow][srcCol] = srcPiece;
	_grid[dstRow][dstCol] = dstPiece;
	srcPiece->setPosition(srcRow, srcCol);
	if (selfCheck)
		return 4;
	// (המהלך חוקי - מבצעים אותו ומחזירים 0 (רגיל) או 1 (שח ליריב
	return movePiece(srcRow, srcCol, dstRow, dstCol);
}
// בודקת האם המלך בצבע הנתון מאוים על ידי אחד מכלי היריב
bool Board::isCheck(bool color)
{
	King* targetKing = color ? _whiteKing : _blackKing;
	if (targetKing == nullptr)
		return false;
	int kingRow = targetKing->getRow();
	int kingCol = targetKing->getCol();

	// עוברים על כל המשבצות בלוח ובודקים אם יש כלי של היריב שיכול להכות את המלך
	for (int r = 0; r < 8; r++)
	{
		for (int c = 0; c < 8; c++)
		{
			Piece* p = _grid[r][c];
			if (p != nullptr && p->getColor() != color)
			{
				if (p->isValidMove(kingRow, kingCol, this))
				{
					return true;
				}
			}
		}
	}
	return false;
}
// מחזירה מחרוזת המייצגת את הלוח להדפסה ברורה בקונסול
std::string Board::getBoardString()
{
	std::string res = "";
	for (int r = 0; r < 8; r++)
	{
		for (int c = 0; c < 8; c++)
		{
			if (_grid[r][c] == nullptr)
			{
				res += "# ";
			}
			else
			{
				res += _grid[r][c]->getType();
				res += ' ';
			}
		}
		res += '\n';
	}
	return res;
}
