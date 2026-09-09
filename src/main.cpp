#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <chrono>
#include <cstdlib>

#include "randutils.hpp"
#include "extract.hpp"
#include "match.hpp"
#include "acm.hpp"
#include "evaluate.hpp"
#include "print_solution.hpp"

using namespace std::literals::chrono_literals;

void usage( char* name )
{
	std::cout << "Usage: " << name << " INSTANCE_FILE [seed]\n";
}

///////////////////////

int main( int argc, char **argv )
{
	if( argc < 2 || argc > 3 )
	{
		usage(argv[0]);
		return EXIT_FAILURE;
	}

	double TIMEOUT = 60000; // 1m = 60000ms	
	std::chrono::duration<double,std::milli> elapsed_time( 0 );
	std::chrono::time_point<std::chrono::steady_clock> start( std::chrono::steady_clock::now() );
	
	/*
	 * Extract data from instance file
	 */
	std::string filename( argv[1] );
	int number_teams;
	std::vector< std::vector<int> > distances;
	extract_data_from_file( filename, number_teams, distances );

	if( number_teams % 2 != 0 )
	{
		std::cout << "The number of teams must be even. In the given instance file, it is " << number_teams << ".\n";
		return EXIT_FAILURE;
	}

	std::cout << "Timeout: " << TIMEOUT << "ms\n";
	
	long fitness = std::numeric_limits<long>::max();
	long best_fitness = std::numeric_limits<long>::max();
	std::vector<Match> best_solution;
	long iterations = 0;
	
	randutils::mt19937_rng rng;
	if( argc == 3 )
		rng.seed( std::stoi( argv[2] ) );

	do
	{	
		/*
		 * Draw a random solution using the Alternating Circle Method
		 */
		auto solution = acm( number_teams, rng );

		/*
		 * Evaluate the fitness
		 */	
		fitness = evaluate( solution, number_teams, distances );
		
		if( fitness < best_fitness )
		{
			best_fitness = fitness;
			best_solution = solution;
		}

		++iterations;
		elapsed_time = std::chrono::steady_clock::now() - start;
	} while( elapsed_time.count() < TIMEOUT );
	
	std::cout << "Fitness: " << best_fitness << "\n";
	std::cout << "Iterations: " << iterations << "\n";
	print_solution( best_solution, number_teams );
	
	return EXIT_SUCCESS;
}
