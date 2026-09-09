#include <numeric>

#include "evaluate.hpp"

long evaluate( const std::vector<Match>& solution, int number_teams, const std::vector< std::vector<int> >& distances )
{
	long fitness = 0;
	std::vector<int> last_position( number_teams );
	std::iota( last_position.begin(), last_position.end(), 0 ); // everbody starts at home
	
	for( const auto& sol: solution )
	{
		// home team returns home, if they were away
		fitness += distances[ last_position[ sol.home() ] ][ sol.home() ];
		last_position[ sol.home() ] = sol.home();

		// away team goes to home team's city
		fitness += distances[ last_position[ sol.away() ] ][ sol.home() ];
		// away team remains at home team's city
		last_position[ sol.away() ] = sol.home();
	}

	// Everybody returns home
	for( int t = 0 ; t < number_teams ; ++t )
		fitness += distances[ last_position[ t ] ][ t ];

	return fitness;
}
