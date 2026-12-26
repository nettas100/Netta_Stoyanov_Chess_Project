#pragma once

class Board;

class Piece // מחלקה שמייצגת כלי כללי על הלוח
{
protected:
	bool _color; //צבע הכלי (true = לבן, false = שחור)
	char _type; //שם הכלי
	int _row; // השורה של הכלי על הלוח
	int _col; // העמודה של הכלי על הלוח

public:
	Piece(bool color, char type, int row, int col);
	virtual ~Piece();

	bool getColor() const;
	char getType() const;
	int getRow() const;
	int getCol() const;

	void setPosition(int row, int col);
	
	//(פעולה שבודקת עם הכלי יכול לזוז למשבצת שהוא רוצה (האם המסע חוקי
	virtual bool isValidMove(int dstRow, int dstCol, Board* board) = 0;
};