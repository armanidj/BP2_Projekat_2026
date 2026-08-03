// BP2_Projekat_2026_cpp.cpp : This file contains the 'main' function. Program execution begins and ends there.
//


#include <iostream>
#include <fstream>
#include <sstream>
#include "input.hpp"
#include "plan.hpp"
#include "optimize.hpp"
#include "output.hpp"

using namespace std;

int main()
{
	auto filename = "primer_ulaza.json";
	const std::string query = "SELECT ime, stipendijaId FROM Stipendija, Student WHERE godinaUpisa > 2022";


	Dbase dbase = load_json(filename);
	Query q = parse_query(query, dbase);

	Plan plan = create_plan(q, dbase);

	optimize_plan(plan, dbase);

	print_plan(plan);
	
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
