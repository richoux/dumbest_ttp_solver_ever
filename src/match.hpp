#pragma once

struct Match
{
	int home;
	int away;
	
	Match( int h, int a )
		: home(h),
		  away(a)
	{ }

	Match()	{ }
};
