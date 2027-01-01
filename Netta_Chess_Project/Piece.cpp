#include "Piece.h"

//(מאתחל את תכונות הכלי (צבע, שם, שורה, עמודה
Piece::Piece(bool color, char type, int row, int col)
	: _color(color), _type(type), _row(row), _col(col)
{
}

Piece::~Piece()
{
}

bool Piece::getColor() const
{
	return _color;
}

char Piece::getType() const
{
	return _type;
}

int Piece::getRow() const
{
	return _row;
}

int Piece::getCol() const
{
	return _col;
}
// מעדכנת את המיקום של הכלי על הלוח
void Piece::setPosition(int row, int col)
{
	_row = row;
	_col = col;
}
