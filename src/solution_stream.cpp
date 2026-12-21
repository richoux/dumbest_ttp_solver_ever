#include "solution_stream.hpp"

std::stringstream solution_stream( const std::vector<Match>& solution, int number_teams )
{
	std::stringstream stream;
	for( const auto& sol: solution )
		stream << sol.home() << "-" << sol.away() << "_";
	return stream;
}
