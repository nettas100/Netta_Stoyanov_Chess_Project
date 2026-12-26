#include <iostream>
#include "Board.h"

int main()
{
	Board board;

	// (מחרוזת התחלתית לבדיקת מלכים וצריחים (64 תווים
	std::string startBoard =
		"r###k##r"
		"########"
		"########"
		"########"
		"########"
		"########"
		"########"
		"R###K##R";

	board.initBoard(startBoard);

	std::cout << "Initial Board:\n" << board.getBoardString() << std::endl;

	// (בדיקת מהלך חוקי של צריח לבן (קוד 0
	std::cout << "Move R (7,0) -> (5,0) [Expected 0]: " << board.isMoveValid(7, 0, 5, 0, true) << std::endl;

	// (בדיקת תור שגוי - ניסיון להזיז כלי שחור בתור הלבן (קוד 2
	std::cout << "Move r (0,0) -> (2,0) on White's turn [Expected 2]: " << board.isMoveValid(0, 0, 2, 0, true) << std::endl;

	// (בדיקת ניסיון לעלות על כלי מאותו צבע - צריח לבן על מלך לבן (קוד 3
	std::cout << "Move R (7,7) -> (7,4) Friendly Piece [Expected 3]: " << board.isMoveValid(7, 7, 7, 4, true) << std::endl;

	// (בדיקת אינדקס מחוץ לגבולות הלוח (קוד 5
	std::cout << "Move R (5,0) -> (9,0) Out of Bounds [Expected 5]: " << board.isMoveValid(5, 0, 9, 0, true) << std::endl;

	// (בדיקת משבצת מקור ויעד זהות - הכלי לא זז (קוד 7
	std::cout << "Move R (5,0) -> (5,0) Same Square [Expected 7]: " << board.isMoveValid(5, 0, 5, 0, true) << std::endl;

	// (בדיקת מהלך שגורם לשח על המלך השחור (קוד 1
	std::cout << "Move R (5,0) -> (5,4) Check [Expected 1]: " << board.isMoveValid(5, 0, 5, 4, true) << std::endl;

	// (בדיקת תנועה לא חוקית של צריח באלכסון (קוד 6
	std::cout << "Move r (0,0) -> (1,1) Invalid [Expected 6]: " << board.isMoveValid(0, 0, 1, 1, false) << std::endl;

	// (בדיקת חשיפת מלך לשח עצמי (קוד 4
	std::cout << "Move k (0,4) -> (1,4) Self-Check [Expected 4]: " << board.isMoveValid(0, 4, 1, 4, false) << std::endl;

	// (מהלך חוקי של המלך השחור הצידה כדי לצאת משח (קוד 0
	std::cout << "Move k (0,4) -> (0,3) Escape Check [Expected 0]: " << board.isMoveValid(0, 4, 0, 3, false) << std::endl;

	std::cout << "\nBoard After Moves:\n" << board.getBoardString() << std::endl;

	return 0;
}
