#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <map>
#include <chrono>
#include <cstdlib>

#include "randutils.hpp"
#include "extract.hpp"
#include "match.hpp"
#include "acm.hpp"
#include "evaluate.hpp"
#include "print_solution.hpp"
#include "solution_stream.hpp"

using namespace std::literals::chrono_literals;

void usage( char* name )
{
	std::cout << "Usage: " << name << " INSTANCE_FILE [count=0/1] [seed]\n";
}

///////////////////////

int main( int argc, char **argv )
{
	if( argc < 2 || argc > 4 )
	{
		usage(argv[0]);
		return EXIT_FAILURE;
	}

	double TIMEOUT = 1000; //60000; // 1m = 60000ms	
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
	std::map<std::string, int> number_solutions;
	
	long iterations = 0;
	int should_count = 0;
	
	if( argc >= 3 )
		should_count = std::stoi( argv[2] );

	randutils::mt19937_rng rng;
	if( argc == 4 )
		rng.seed( std::stoi( argv[3] ) );

	std::vector<Match> solution( number_teams * ( number_teams - 1 ) );
	std::vector<int> teams( number_teams );
	std::iota( teams.begin(), teams.end(), 0 ); // start team numbers by 0
	
	do
	{	
		/*
		 * Draw a random solution using the Alternating Circle Method
		 */
		acm( solution, teams, number_teams, rng );

		/*
		 * Count the occurence of generated solutions
		 */
		if( should_count == 1 )
		{
			auto stream = solution_stream( solution, number_teams );
			if( !number_solutions.contains( stream.str() ) )
				number_solutions[ stream.str() ] = 1;
			else
				++number_solutions[ stream.str() ];
		}
		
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
	if( should_count == 1 )
		std::cout << "Number of different solutions: " << number_solutions.size() << "\n";
	print_solution( best_solution, number_teams );
	
	return EXIT_SUCCESS;
}
