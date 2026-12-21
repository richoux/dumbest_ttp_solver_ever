#pragma once

#include <vector>

#include "match.hpp"
#include "randutils.hpp"

std::vector<Match> acm( std::vector<Match>& schedule,
                        std::vector<int>& teams,
                        int number_teams,
                        randutils::mt19937_rng& rng );
