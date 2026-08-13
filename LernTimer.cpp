// LernTimer.cpp: Definiert den Einstiegspunkt für die Anwendung.
//

#include <thread>
#include <cstdlib>
#include <format>

#include "LernTimer.h"

void LernTimer::cli() {
	int state{ 0 };
	bool run_ = true;
	while (run_) {
		menu_out(state);
		int status = getch_call();
		navigieren(state, status, max_num_of_rows);
		if (status == 13) {
			switch (state) {
			case 0:
				set_timer();
				break;
			case 1:
				start_timer();
				break;
			case 2:
				musik_setzen();
				break;
			case 3:
				run_ = false;
				break;
			}//switch state ment
		}//if eingabe == enter
	}//while loop_laufen
	std::cout << '\n' << "Beende Programm." << '\n';
}

void LernTimer::menu_out(const unsigned& row) {
	std::cout << "\033[2J\033[1;1H" << " Timer setzen\n"
		<< " Timer starten\n" 
		<< " Musik setzten\n"
		<< " Programm schliessen\n";
	std::string out = "\033[" + std::to_string(row + 1) + ";0H";
	std::cout << out << ">";
}

int LernTimer::getch_call() {
	int a = _getch();
	if (a == 224) {
		int b = _getch(); return b;
	}
	return a;
}

void LernTimer::start_timer() {
	if (timer_minuten == 0) {
		std::cout << "Du musst erst einen Timer setzen!\n";
		std::this_thread::sleep_for(std::chrono::milliseconds(wait_time));
		return;
	}
	std::cout << "\033[2J\033[1;1H" << "Timer gestartet!\n";
	int min_count_down = timer_minuten;
	int sec_count_down = 0;
	std::this_thread::sleep_for(std::chrono::seconds(1));
	while (min_count_down > 0 || sec_count_down > 0) {
		std::string out;
		if (sec_count_down > 9) {
			out = std::format("{}:{}\n", min_count_down, sec_count_down);
		}
		else
		{
			out = std::format("{}:0{}\n", min_count_down, sec_count_down);
		}
		if (sec_count_down == 0) { sec_count_down = 60; min_count_down--; }
		sec_count_down--;
		std::cout << "\033[2J\033[1;1H" << out;
		std::this_thread::sleep_for(std::chrono::milliseconds(timer_refreshrate_ms));
	}
	std::string command = user_set_music.empty() ? std::string("start ") + song_to_open : std::string("start ") + user_set_music;
	system(command.c_str());
	return;
}

void LernTimer::navigieren(int& state, const int& input, const int& max) {
	if (input == 72 && state > 0) { state -= 1; }
	if (input == 80 && state < max) { state += 1; }
}

void LernTimer::set_timer() {
	std::cout << "\033[2J\033[1;1H" << "Wie viele Minuten soll er Timer gehen?\n";
	std::cin >> timer_minuten;
	std::cout << "Erfolgreich!\n";
	std::this_thread::sleep_for(std::chrono::milliseconds(wait_time));
	return;
};

void LernTimer::musik_setzen() {
	std::cout << "\033[2J\033[1;1H" << "Kopier einfach den Link ein!\n";
	std::cin >> user_set_music;
	std::cout << "Erfolgreich!\n";
	std::this_thread::sleep_for(std::chrono::milliseconds(wait_time));
	return;
}

int main()
{
	LernTimer LT;
	LT.cli();
}
