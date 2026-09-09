#include <numeric>

#include "acm.hpp"

std::vector<Match> acm( int number_teams, randutils::mt19937_rng& rng )
{
	std::vector<Match> schedule;
	std::vector<int> teams( number_teams );
	std::iota( teams.begin(), teams.end(), 0 ); // start team numbers by 0

	// int pivot = rng.pick( teams ); // choose a random pivot team
	int pivot = 0;
	bool upward = rng.pick( {true, false} );	
	
	rng.shuffle( teams );

	for( int round = 0 ; round < 2 * ( number_teams - 1 ) - 1 ; ++round )
	{
		// Make matches of the round
		if( upward )
			for( int t = 0 ; t < number_teams / 2 ; ++t )
				schedule.emplace_back( teams[t], teams[number_teams-1-t] );
		else
			for( int t = 0 ; t < number_teams / 2 ; ++t )
				schedule.emplace_back( teams[number_teams-1-t], teams[t] );
		
		// circular permutation, except the pivot.
		// Here, we rotate to the left, unlike the paper "A Constructive
		// Method to Build Many Valid Initial Solutions for the Traveling
		// Tournament Problem" where rotations were to the right, but it
		// does not matter.
		int current = (pivot + 1) % number_teams;
		int next;
		int tmp = teams[current];
		for( int i = 0 ; i < number_teams - 2 ; ++i )
		{
			next = (current + 1) % number_teams;
			teams[current] = teams[next];
			current = next;
		}
		teams[current] = tmp;
		
		// alternate
		upward = !upward;
	}

	// Make matches of the final round
	if( upward )
		for( int t = 0 ; t < number_teams / 2 ; ++t )
			schedule.emplace_back( teams[t], teams[number_teams-1-t] );
	else
		for( int t = 0 ; t < number_teams / 2 ; ++t )
			schedule.emplace_back( teams[number_teams-1-t], teams[t] );	
	
	return schedule;
}
