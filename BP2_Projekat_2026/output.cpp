#include "output.hpp"

#include <iostream>

void print_plan(const Plan& plan) {

	std::cout << "Plan izvrsavanja za dati upit: " << std::endl << std::endl;
	
	for (int i = 0; i < plan.executions.size(); i++) {
		switch (plan.executions[i].type) {
		case Execution::Type::Projection:
				switch (plan.executions[i].operation) {
				case Execution::Operation::SimpleProjection:
					std::cout << "Jednostavna projekcija" << std::endl;
					break;
				}
				break;
		case Execution::Type::Restriction:
				switch (plan.executions[i].operation) {
				case Execution::Operation::EqualsRestriction:
					std::cout << "Restrikcija (operator jednakosti)" << std::endl;
					break;

				case Execution::Operation::CompareRestriction:
					std::cout << "Restrikcija (operator poredjenja)" << std::endl;
					break;

				case Execution::Operation::ComplexRestriction:
					std::cout << "Restrikcija (drugi tipovi poredjenja)" << std::endl;
					break;
				}
				std::cout << "Atribut za restrikciju: " << plan.executions[i].attribute.name << std::endl;
				break;
		case Execution::Type::Join:
				switch (plan.executions[i].operation) {
				case Execution::Operation::NestedLoopJoin:
					std::cout << "Spajanje (ugnjezdena petlja)" << std::endl;
					break;
				case Execution::Operation::BlockNestedLoopJoin:
					std::cout << "Spajanje (ugnjezdena petlja sa blokovima)" << std::endl;
					break;
				case Execution::Operation::IndexNestedLoopJoin:
					std::cout << "Spajanje (ugnjezdena petlja sa indeksom)" << std::endl;
					break;
				case Execution::Operation::MergeJoin:
					std::cout << "Spajanje (merge join)" << std::endl;
					break;
				case Execution::Operation::HashJoin:
					std::cout << "Spajanje (hash indeksom)" << std::endl;
					break;
				}
				std::cout << "Tabela za spajanje: " << plan.executions[i].table.name << std::endl;
				std::cout << "Tabele nad kojim se spaja : ";
				for (int j = 0; j < plan.executions[i].joinTables.size(); j++) {
					std::cout << plan.executions[i].joinTables[j].name << " ";
				}
				std::cout << std::endl;
				break;
		}
		std::cout << "Cena: " << plan.executions[i].cost << std::endl << std::endl;
	}
	std::cout << "Ukupna cena plana: " << plan.total_cost << std::endl;
}
