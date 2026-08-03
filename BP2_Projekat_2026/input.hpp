#pragma once

#include "json.hpp"
#include <fstream>
#include <sstream>

// Database

struct Index {
	std::string name;
	std::vector<std::string> attributes;
	std::string type;
	bool clustered;
	int treeHeight;
};
inline void from_json(const nlohmann::json& j, Index& i)
{
	j.at("name").get_to(i.name);
	j.at("attributes").get_to(i.attributes);
	j.at("type").get_to(i.type);
	j.at("clustered").get_to(i.clustered);

	if (j.contains("treeHeight"))
		j.at("treeHeight").get_to(i.treeHeight);
	else
		i.treeHeight = 0;
}


struct Attribute {
	std::string name;
	std::string type;
	bool unique;
	int distinctValues;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Attribute, name, type, unique, distinctValues)


struct Table {
	std::string name;
	int rowCount;
	int blockCount;
	int rowsPerBlock;
	std::vector<Attribute> attributes;
	std::vector<Index> indexes;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Table, name, rowCount, blockCount, rowsPerBlock, attributes, indexes)


struct Schema {
	std::vector<Table> tables;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Schema, tables)


struct Dbase {
	int bufferBlocks;
	Schema schema;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Dbase, bufferBlocks, schema)

// Query 

struct Select {
	Attribute attribute;
};

struct From {
	Table table;
};

struct Where {
	Attribute attribute;
	std::string rightOp;
	enum Operation {
		Equals,
		Comparison,
		Other
	};
	Operation op;
	bool isJoinCondition;
};

struct OrderBy {
	Attribute attribute;
};

struct Query {
	std::vector<Select> select;
	std::vector<From> from;
	std::vector<Where> where;
	std::vector<OrderBy> orderBy;
};

Dbase load_json(const char* filename);
Query parse_query(const std::string query, Dbase dbase);