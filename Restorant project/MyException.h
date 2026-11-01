#pragma once
#include<iostream>
using namespace std;
class MyException :public exception {
	string text;
	int line;
	string datetime;
public:
	MyException() {
		this->text = "Unknown exception";
		this->line = 0;
		this->datetime = __DATE__;
	}
	MyException(string text, int line) {
		this->text = text;
		this->line = line;
		this->datetime = __DATE__;
	}

	void what(){
		cout << "Error Message: " << text << endl;
		cout << "Line: " << line << endl;
		cout << "Date: " << datetime << endl;
	}
};