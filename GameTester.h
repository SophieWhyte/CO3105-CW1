#ifndef GAMETESTER_H_
#define GAMETESTER_H_

#include <string>
#include "GameEntities.h"

#define USE_COLOR 1 // change this to 0 if your terminal does not display colours correctly

#define FG_RESET   "\033[0m"
#define FG_RED     "\033[31m"
#define FG_GREEN   "\033[32m"
#define FG_YELLOW  "\033[33m"

class GameTester {
public:
	GameTester();

	// obj
	void testa();
	void testb();
	void testc();

	// player
	void testd();
	void teste();
	void testf();

	// pickup, inv
	void testg();
	void testh();
	void testi();

	// basic attack, heal, use
	void testj();
	void testk();
	void testl();
	void testm();
	void testn();
	void testo();

	// exceptions
	void testp();
	void testq();
	void testr();

	// hidden / unused
	void tests();
	void testt();
	void testu();
	void testv();
	void testw();
	void testx();
	void testy();
	void testz();

private:

	// three overloaded/templated  versions
	void errorOut_(const std::string& errMsg, unsigned int errBit);
	void errorOut_(const std::string& errMsg, std::string_view expRes, std::string_view errRes, unsigned int errBit);
	void errorOut_(const std::string& errMsg, int expRes, int errRes, unsigned int errBit);

	void passOut_();

	char error_;
	std::string funcname_;
};

#endif /* GAMETESTER_H_ */
