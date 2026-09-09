#pragma once

#include <vector>

#include "match.hpp"
#include "randutils.hpp"

std::vector<Match> acm( int number_teams, randutils::mt19937_rng& rng );
