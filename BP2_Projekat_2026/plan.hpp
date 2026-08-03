#pragma once

#include <deque>
#include <string>
#include "input.hpp"

struct Query;
struct Dbase;

struct Execution {
	enum class Type {
		Projection,
		Join,
		Restriction,
		Sort
	};
	enum class Operation {
		// SELECT...
		SimpleProjection,

		//FROM...
		NestedLoopJoin,
		BlockNestedLoopJoin,
		IndexNestedLoopJoin,
		MergeJoin,
		HashJoin,

		//WHERE...
		EqualsRestriction,
		CompareRestriction,
		ComplexRestriction,

		//ORDER BY...
		ExternalSortMerge,

		//First pass
		Unassigned
	};
	Type type;
	Operation operation;
	Attribute attribute; // samo za WHERE
	Table table;
	std::vector<Table> joinTables; // samo za JOIN
	int cost;
	int rows;
};

struct Plan {
	std::deque<Execution> executions;
	int total_cost;
	int total_rows;
};

Plan create_plan(Query q, Dbase dbase);