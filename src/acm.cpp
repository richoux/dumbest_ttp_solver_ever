#include <numeric>
#include <algorithm>

#include "acm.hpp"

std::vector<Match> acm( std::vector<Match>& schedule,
                        std::vector<int>& teams,
                        int number_teams,
                        randutils::mt19937_rng& rng )
{
	int pivot_index = rng.pick( {0, ( number_teams / 2 ) - 1, number_teams / 2, number_teams - 1} ); // choose a random pivot team

	int match_number = 0;
	bool upward = rng.pick( {true, false} );	
	bool swap_two_rounds = number_teams >= 6;
	
	rng.shuffle( teams );

	for( int round = 0 ; round < 2 * ( number_teams - 1 ) - 1 ; ++round )
	{
		// Make matches of the round
		if( upward )
			for( int t = 0 ; t < number_teams / 2 ; ++t )
			{
				schedule[match_number].home = teams[t];
				schedule[match_number++].away = teams[number_teams-1-t];
			}
		else
			for( int t = 0 ; t < number_teams / 2 ; ++t )
			{
				schedule[match_number].home = teams[number_teams-1-t];
				schedule[match_number++].away = teams[t];
			}
		
		// Circular permutation, except the pivot.
		// Here, we rotate to the left, unlike the paper "A Constructive
		// Method to Build Many Valid Initial Solutions for the Traveling
		// Tournament Problem" where rotations were to the right, but it
		// does not matter.
		int current = (pivot_index + 1) % number_teams;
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
		{
			schedule[match_number].home = teams[t];
			schedule[match_number++].away = teams[number_teams-1-t];
		}
	else
		for( int t = 0 ; t < number_teams / 2 ; ++t )
		{
			schedule[match_number].home = teams[number_teams-1-t];
			schedule[match_number++].away = teams[t];
		}

	if( swap_two_rounds )
	{
		int round_1 = rng.uniform( 0, 2 * ( number_teams - 1 ) - 1 );
		int round_2 = rng.uniform( 0, 2 * ( number_teams - 1 ) - 1 );
		while( round_1 == round_2 )
			round_2 = rng.uniform( 0, 2 * ( number_teams - 1 ) - 1 );

		std::vector<Match> tmp( number_teams / 2 );
		std::copy_n( schedule.begin() + round_1 * ( number_teams / 2 ),
		             number_teams / 2,
		             tmp.begin() );
		std::copy_n( schedule.begin() + round_2 * ( number_teams / 2 ),
		             number_teams / 2,
		             schedule.begin() + round_1 * ( number_teams / 2 ) );
		std::copy_n( tmp.begin(),
		             number_teams / 2,
		             schedule.begin() + round_2 * ( number_teams / 2 ) );
	}
	
	return schedule;
}
