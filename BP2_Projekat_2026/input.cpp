#include "input.hpp"

Dbase load_json(const char* filename)
{
	std::ifstream i("primer_ulaza.json");

	if (!i.is_open()) {
		throw std::runtime_error("File not found");
	}
	nlohmann::json j;

	i >> j;
	return j.get<Dbase>();
	
}

Query parse_query(const std::string query, Dbase dbase)
{

	Query* q = new Query();

	std::string selectString;
	std::string fromString;
	std::string whereString;
	std::string orderByString;

	size_t selectPos = query.find("SELECT");
	size_t fromPos = query.find("FROM");
	size_t wherePos = query.find("WHERE");
	size_t orderByPos = query.find("ORDER BY");

	selectString = query.substr(0, fromPos);

	if (wherePos != std::string::npos)
	{
		fromString = query.substr(fromPos, wherePos - fromPos);

		if (orderByPos != std::string::npos)
		{
			whereString = query.substr(
				wherePos,
				orderByPos - wherePos
			);

			orderByString = query.substr(orderByPos);
		}
		else
		{
			whereString = query.substr(wherePos);
		}
	}
	else if (orderByPos != std::string::npos)
	{
		fromString = query.substr(
			fromPos,
			orderByPos - fromPos
		);

		orderByString = query.substr(orderByPos);
	}
	else
	{
		fromString = query.substr(fromPos);
	}

	selectString = selectString.substr(7);   // SELECT ... bez SELECT
	fromString = fromString.substr(5);       // FROM ... bez FROM
	if (whereString.length() > 0) whereString = whereString.substr(6);     // WHERE ... bez WHERE
	if (orderByString.length() > 0) orderByString = orderByString.substr(9); // ORDER BY ... bez ORDER BY

	std::stringstream ss1(selectString);
	std::string token;

	while (std::getline(ss1, token, ','))
	{
		Select* s = new Select();

		token.erase(0, token.find_first_not_of(" "));
		token.erase(token.find_last_not_of(" ") + 1);

		size_t dot = token.find('.');

		if (dot != std::string::npos)
		{
			std::string tableName = token.substr(0, dot);
			std::string attributeName = token.substr(dot + 1);

			s->attribute.name = attributeName;
		}
		else
		{
			s->attribute.name = token;
		}

		q->select.push_back(*s);
	}

	std::stringstream ss2(fromString);

	while (std::getline(ss2, token, ','))
	{
		From* f = new From();

		token.erase(0, token.find_first_not_of(" "));
		token.erase(token.find_last_not_of(" ") + 1);

		//trazimo u dbase tu tabelu

		for (int i = 0; i < dbase.schema.tables.size(); i++)
		{
			if (dbase.schema.tables[i].name == token)
			{
				f->table = dbase.schema.tables[i];
				break;
			}
		}

		q->from.push_back(*f);
	}

	if (!orderByString.empty())
	{
		OrderBy* ob = new OrderBy();

		ob->attribute.name = orderByString;

		q->orderBy.push_back(*ob);
	}

	size_t start = 0;

	while (true)
	{
		size_t pos = whereString.find("AND", start);

		std::string cond;

		if (pos == std::string::npos)
		{
			cond = whereString.substr(start);
		}
		else
		{
			cond = whereString.substr(start, pos - start);
		}

		// parsiranje jednog uslova

		if (cond != "") cond.erase(std::remove(cond.begin(), cond.end(), ' '), cond.end());

		Where* w = new Where();

		if (cond.find('=') != std::string::npos)
		{
			size_t opPos = cond.find('=');

			w->attribute.name = cond.substr(0, opPos);
			w->rightOp = cond.substr(opPos + 1);
			w->op = Where::Equals;
		}
		else if (cond.find('>') != std::string::npos)
		{
			size_t opPos = cond.find('>');

			w->attribute.name = cond.substr(0, opPos);
			w->rightOp = cond.substr(opPos + 1);
			w->op = Where::Comparison;
		}
		else if (cond.find('<') != std::string::npos)
		{
			size_t opPos = cond.find('<');

			w->attribute.name = cond.substr(0, opPos);
			w->rightOp = cond.substr(opPos + 1);
			w->op = Where::Comparison;
		}

		w->isJoinCondition =
			w->attribute.name.find('.') != std::string::npos &&
			w->rightOp.find('.') != std::string::npos;

		q->where.push_back(*w);

		if (pos == std::string::npos)
			break;

		start = pos + 3;
	}

	return (*q);
}
