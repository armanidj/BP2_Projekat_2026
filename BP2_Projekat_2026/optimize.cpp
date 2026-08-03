#include "optimize.hpp"


void optimize_where(Plan& plan, const Dbase& dbase) {
	for (int i = 0; i < plan.executions.size(); i++) {
		if (plan.executions[i].type == Execution::Type::Restriction) {

			// gledamo koliko redova ocekujemo da ce biti rezultat WHERE-a
			if (plan.executions[i].operation == Execution::Operation::EqualsRestriction) {
				for (int j = 0; j < plan.executions[i].table.attributes.size(); j++) {
					if (plan.executions[i].table.attributes[j].name == plan.executions[i].table.name) {
						plan.executions[i].rows = plan.executions[i].table.attributes[j].distinctValues;
						break;
					}
				}
			}

			// pausalna procena
			else if (plan.executions[i].operation == Execution::Operation::CompareRestriction) {
				plan.executions[i].rows = ceil(plan.executions[i].table.rowCount / 2.0);
			}
			// pausalna procena
			else if (plan.executions[i].operation == Execution::Operation::ComplexRestriction) {
				plan.executions[i].rows = ceil(plan.executions[i].table.rowCount / 4.0);
			}
			// cena = broj redova / broj blokova u baferu
			plan.executions[i].cost = plan.executions[i].rows / plan.executions[i].table.rowsPerBlock;
		}

		

	}	
}

void optimize_join(Plan& plan, const Dbase& dbase) {
	for (int i = 0; i < plan.executions.size(); i++) {
		if (plan.executions[i].type == Execution::Type::Join) {

			// trazimo restrikciju koja je povezana sa ovom tabelom
			for (int j = 0; j < plan.executions.size(); j++) {
				if (plan.executions[j].type == Execution::Type::Restriction
					&& plan.executions[j].table.name == plan.executions[i].table.name) {
					// prvo azuriramo broj redova
					plan.executions[i].rows = plan.executions[j].rows;

				}
			}

			// trazimo da li postoji indeks za zajednicki atribut
			bool indexFound = false;


			for (int j = 0; j < plan.executions[i].joinTables.back().attributes.size(); j++) {
				if (plan.executions[i].joinTables.back().attributes[j].name == plan.executions[i].attribute.name) {
					for (int k = 0; k < plan.executions[i].table.indexes.size(); k++) {
						for (int l = 0; l < plan.executions[i].table.indexes[k].attributes.size(); l++) {
							if (plan.executions[i].table.indexes[k].attributes[l] == plan.executions[i].attribute.name) {
								if (plan.executions[i].table.indexes[k].type == "B_PLUS_TREE") {
									plan.executions[i].operation = Execution::Operation::IndexNestedLoopJoin;
									plan.executions[i].cost = (plan.executions[i].rows / plan.executions[i].table.rowsPerBlock) + plan.executions[i].table.indexes[k].treeHeight;
								}
								else if (plan.executions[i].table.indexes[k].type == "HASH") {
									plan.executions[i].operation = Execution::Operation::HashJoin;
									plan.executions[i].cost = plan.executions[i].rows / plan.executions[i].table.rowsPerBlock;
								}
								indexFound = true;
								break;
							}
						}
					}

					//for (int k = 0; k < plan.executions[i].table.indexes.size(); k++) {
					//	for (int l = 0; l < plan.executions[i].table.indexes[k].attributes.size(); l++) {
					//		if (plan.executions[i].table.indexes[k].attributes[l] == plan.executions[j].attribute.name) {
					//			if (plan.executions[i].table.indexes[k].type == "B_PLUS_TREE") {
					//				plan.executions[i].operation = Execution::Operation::IndexNestedLoopJoin;
					//				plan.executions[i].cost = (plan.executions[j].rows / plan.executions[i].table.rowsPerBlock) + plan.executions[i].table.indexes[k].treeHeight;
					//			}
					//			else if (plan.executions[i].table.indexes[k].type == "HASH") {
					//				plan.executions[i].operation = Execution::Operation::HashJoin;
					//				plan.executions[i].cost = plan.executions[j].rows / plan.executions[i].table.rowsPerBlock;

					//			}
					//			indexFound = true;
					//			break;
					//		}
					//		if (indexFound) break;
					//	}
					//}
					


				}
			}

			if (!indexFound) {
				if ((plan.executions[i].rows / plan.executions[i].table.rowsPerBlock) < dbase.bufferBlocks) {
					plan.executions[i].operation = Execution::Operation::MergeJoin;
					plan.executions[i].cost = plan.executions[i].rows / plan.executions[i].table.rowsPerBlock;
				}
				else {
					plan.executions[i].operation = Execution::Operation::BlockNestedLoopJoin;
					plan.executions[i].cost = (plan.executions[i].rows / plan.executions[i].table.rowsPerBlock) * (plan.executions[i].table.blockCount / dbase.bufferBlocks);
				}
			}
		}
	}
}
void optimize_plan(Plan& plan, const Dbase& dbase){

	plan.total_cost = 0;

	optimize_where(plan, dbase);
	optimize_join(plan, dbase);

	for (int i = 0; i < plan.executions.size(); i++) {
		plan.total_cost += plan.executions[i].cost;
	}

}
