#include <iostream>

#include "print_solution.hpp"

void print_solution( const std::vector<Match>& solution, int number_teams )
{
	int loop = 0;
	for( const auto& sol: solution )
	{
		std::cout << "(" << sol.home() << ", " << sol.away() << ") ";
		++loop;
		if( loop % ( number_teams / 2 ) == 0 )
			std::cout << std::endl;		
	}
}
