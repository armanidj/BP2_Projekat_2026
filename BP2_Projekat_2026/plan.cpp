#include "plan.hpp"



void plan_select(Plan* p, Query q, Dbase dbase) {
	for (int i = 0; i < q.select.size(); i++) {
		Execution* e = new Execution();

		e->type = Execution::Type::Projection;
		e->operation = Execution::Operation::SimpleProjection;
		
		std::string attribute = q.select[i].attribute.name;

		e->table = Table();
		e->joinTables.clear();

		int cost = 0;
		int rows = 0;

		p->executions.push_back(*e);

		delete e;

	}

}

void plan_from(Plan* p, Query q, Dbase dbase) {

	int total_cost = 0;
	int total_rows = 0;

	int startPos = p->executions.size();

	/* priveremena tabela u kojoj smestamo sve do sada JOINovane tabele
       kako bismo lakse radili JOIN nad vise tabela */
	struct TempTable {
		std::vector<Table> tables;
		int cost;
		int rows;
	};

	TempTable* temp = new TempTable();

	if (q.from.size() > 1) {

		for (int i = 0; i < q.from.size(); i++) {
			Execution* e = new Execution();

			e->type = Execution::Type::Join;
			e->operation = Execution::Operation::Unassigned;

			if (i == 0) {
				temp->tables.push_back(q.from[i].table);
				temp->cost = q.from[i].table.blockCount;
				temp->rows = q.from[i].table.rowCount;
			}

			else {
				temp->cost = temp->cost * q.from[i].table.blockCount;
				temp->rows = temp->rows * q.from[i].table.rowCount;
			}


			
			e->table = q.from[i].table;
			e->joinTables = temp->tables;
			e->cost = temp->cost;
			e->rows = temp->rows;

			if (i != 0) {
				p->executions.push_back(*e);
			}
			delete e;
		}

		for (int i = startPos; i < p->executions.size(); i++) {
			total_cost += p->executions[i].cost;
			total_rows += p->executions[i].rows;
		}

	}

	p->total_cost += total_cost;
	p->total_rows += total_rows;
}


void plan_where(Plan* p, Query q, Dbase dbase) {
	for (int i = 0; i < q.where.size(); i++) {
		Execution* e = new Execution();

		e->type = Execution::Type::Restriction;

		if (q.where[i].op == Where::Equals) {
			e->operation = Execution::Operation::EqualsRestriction;
		}
		else if (q.where[i].op == Where::Comparison) {
			e->operation = Execution::Operation::CompareRestriction;
		}
		else {
			e->operation = Execution::Operation::ComplexRestriction;
		}

		for (int j = 0; j < dbase.schema.tables.size(); j++) {
			for (int k = 0; k < dbase.schema.tables[j].attributes.size(); k++) {
				if (dbase.schema.tables[j].attributes[k].name == q.where[i].attribute.name) {
					e->table = dbase.schema.tables[j];
					e->rows = dbase.schema.tables[j].rowCount;
					e->cost = 0; // cenu ostavljamo trenutno na 0
					e->attribute = dbase.schema.tables[j].attributes[k];
					break;
				}
			}
		}

		

		p->executions.push_back(*e);
	}
}

Plan create_plan(Query q, Dbase dbase)
{
	Plan* plan = new Plan();

	plan_where(plan, q, dbase);
	plan_from(plan, q, dbase);
	plan_select(plan, q, dbase);
	

	return *plan;
}
