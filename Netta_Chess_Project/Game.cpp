#include "Game.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <cstring>

// בנאי שמאתחל את לוח המשחק ואת התור ההתחלתי ללבן
Game::Game() : _board(new Board()), _isWhiteTurn(true)
{
}

// מפרק המשחרר את הזיכרון של הלוח וסוגר את החיבור
Game::~Game()
{
	delete _board;
	_board = nullptr;
	_pipe.close();
}

// מחליפה את התור לשחקן השני
void Game::switchTurn()
{
	_isWhiteTurn = !_isWhiteTurn;
}

// ממירה מחרוזת מהלך לקואורדינטות ובודקת חוקיות מול הלוח
std::string Game::handleMove(std::string moveStr)
{
	if (moveStr.length() < 4)
	{
		return "5";
	}

	// המרת אותיות העמודה (a-h) (ומספרי השורה (1-8) לאינדקסים במערך (0-7
	int srcCol = moveStr[0] - 'a';
	int srcRow = '8' - moveStr[1];
	int dstCol = moveStr[2] - 'a';
	int dstRow = '8' - moveStr[3];

	int code = _board->isMoveValid(srcRow, srcCol, dstRow, dstCol, _isWhiteTurn);

	// אם המהלך חוקי (קוד 0 או 1), מחליפים תור
	if (code == 0 || code == 1)
	{
		switchTurn();
	}

	std::string res = "";
	res += (char)(code + '0');
	return res;
}

// מתחילה את המשחק, מתחברת לממשק הגרפי ומריצה את לולאת המהלכים
void Game::run()
{
	bool isConnect = _pipe.connect();

	std::string ans;
	while (!isConnect)
	{
		std::cout << "cant connect to graphics" << std::endl;
		std::cout << "Do you try to connect again or exit? (0-try again, 1-exit)" << std::endl;
		std::cin >> ans;

		if (ans == "0")
		{
			std::cout << "trying connect again.." << std::endl;
			std::this_thread::sleep_for(std::chrono::milliseconds(5000));
			isConnect = _pipe.connect();
		}
		else
		{
			_pipe.close();
			return;
		}
	}

	// (מחרוזת מצב הלוח ההתחלתי (64 משבצות + 0 לתור הלבן
	std::string initStr = "rnbqkbnrpppppppp################################PPPPPPPPRNBQKBNR0";
	_board->initBoard(initStr);
	_isWhiteTurn = (initStr[64] == '0');

	char msgToGraphics[1024];
	strcpy_s(msgToGraphics, initStr.c_str());

	// שליחת הלוח ההתחלתי לממשק הגרפי
	_pipe.sendMessageToGraphics(msgToGraphics);

	// קבלת המהלך הראשון מהממשק הגרפי
	std::string msgFromGraphics = _pipe.getMessageFromGraphics();

	while (msgFromGraphics != "quit")
	{
		// טיפול במהלך וקבלת קוד התוצאה
		std::string result = handleMove(msgFromGraphics);
		strcpy_s(msgToGraphics, result.c_str());

		// שליחת קוד התוצאה חזרה לממשק הגרפי
		_pipe.sendMessageToGraphics(msgToGraphics);

		// קבלת המהלך הבא
		msgFromGraphics = _pipe.getMessageFromGraphics();
	}

	_pipe.close();
}
