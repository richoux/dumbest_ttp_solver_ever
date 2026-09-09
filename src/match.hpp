#pragma once

class Match
{
	int _home;
	int _away;
	
public:
	Match( int home, int away )
		: _home(home),
		  _away(away)
	{ }

	inline int home() const { return _home; }
	inline int away() const { return _away; }
};
