// LernTimer.h: Includedatei für Include-Standardsystemdateien
// oder projektspezifische Includedateien.

#pragma once

#include <iostream>
#include <chrono>
#include <conio.h> 

 
constexpr int daily_ms = 86400000;

class LernTimer {
	static constexpr int wait_time = 500;
	static constexpr int max_num_of_rows = 3;
	std::string song_to_open = "https://music.youtube.com/watch?v=S1GxqV65Tsg";
	int timer_minuten{ 0 };
	std::string user_set_music{};
	static constexpr int timer_refreshrate_ms = 1000;


	void menu_out(const unsigned& row);
	int getch_call();
	void navigieren(int& state, const int& input, const int& max);
	void set_timer();
	void start_timer();
	void musik_setzen();

public:
	void cli();
};
