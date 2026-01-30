#include "base.h"

using namespace std;

void getCacheSize(int argc, char* argv[])
{
	//puts("\nInput the number of the cache size(Unit:KB)");
	//puts("\n\t(for example:1,2,4,8,16,32,64...2^18)");
	i_cache_size = std::stoi(argv[1]);
	/*if (cin.fail())
	{
		cin.clear();
		cin.sync();
	}*/
	if (i_cache_size < 1 || i_cache_size >= 262144
			|| (i_cache_size & (~i_cache_size + 1)) != i_cache_size)
	{
		getCacheSize(argc, argv);
	}
}

void getCacheLineSize(int argc, char* argv[])
{
	/*puts("\nInput the number of the cacheline size(Unit:Byte)");
	puts("\n\t(for example:1,2,4,8,16,32,64...2^18)");
	cin >> i_cache_line_size;
	if (cin.fail())
	{
		cin.clear();
		cin.sync();
	}*/
	i_cache_line_size = std::stoi(argv[2]);
	if (i_cache_line_size < 1 || i_cache_line_size >= 262144
			|| (i_cache_line_size & (~i_cache_line_size + 1))
					!= i_cache_line_size)
	{
		getCacheLineSize(argc, argv);
	}
}

void getMappingMethod(int argc, char* argv[])
{
	/*short temp = 0;
	puts("\nInput the method of assoiativity between main memory and cache:");
	puts("\n\t directive_mapped:input 1");
	puts("\n\t set_associative:input 2");
	puts("\n\t full_associative:input 3");
	cin >> temp;
	if (cin.fail())
	{
		cin.clear();
		cin.sync();
	}*/
	int temp = 0;
	temp = std::stoi(argv[3]);
	switch (temp)
	{
	case 1:
		t_assoc = direct_mapped;
		break;
	case 2:
		t_assoc = set_associative;
		break;
	case 3:
		t_assoc = full_associative;
		break;
	default:
		getMappingMethod(argc, argv);
	}
}

void getLineCountEachSet(int argc, char* argv[])
{
	/*puts("\nInput the how many lines in each set:");
	puts("\n\t(for example:1,2,4,8,16,32,64...2^18)");
	cin >> i_cache_set;
	if (cin.fail())
	{
		cin.clear();
		cin.sync();
	}*/
	i_cache_set = std::stoi(argv[6]);
	if (i_cache_set < 1 || i_cache_set >= 262144
			|| (i_cache_set & (~i_cache_set + 1)) != i_cache_set)
	{
		getLineCountEachSet(argc, argv);
	}
}

void getReplacePolicy(int argc, char* argv[])
{
	/*short temp;
	puts("\nInput the replacement policy:");
	puts("\n\t FIFO(First In First Out):input 1");
	puts("\n\t LRU(Least Recently Used):input 2");
	puts("\n\t LFU(Least Frequently Used):input 3");
	puts("\n\t Random:input 4");
	cin >> temp;
	if (cin.fail())
	{
		cin.clear();
		cin.sync();
	}*/
	int temp = 2;
	temp = std::stoi(argv[5]);
	switch (temp)
	{
	case 1:
		t_replace = FIFO;
		break;
	case 2:
		t_replace = LRU;
		break;
	case 3:
		t_replace = LFU;
		break;
	case 4:
		t_replace = Random;
		break;
	default:
		getReplacePolicy(argc, argv);
	}
}

void getWritePolicy(int argc, char* argv[])
{
	/*short temp;
	puts("\nInput write policy:");
	puts("\n\t Write through:input 1");
	puts("\n\t Write back:input 2");
	cin >> temp;
	if (cin.fail())
	{
		cin.clear();
		cin.sync();
	}*/
	int temp =0;
	temp = std::stoi(argv[4]);
	switch (temp)
	{
	case 1:
		t_write = write_through;
		break;
	case 2:
		t_write = write_back;
		break;
	default:
		getWritePolicy(argc, argv);
	}
}

void GetInput(int argc, char* argv[])
{
	getCacheSize(argc, argv);
	getCacheLineSize(argc, argv);
	getMappingMethod(argc, argv);
	if (t_assoc == direct_mapped) //If the associativity_way is direct_mapped,the replacement polacy can be none only;
	{
		t_replace = none;
		getWritePolicy(argc, argv);
	}
	else if (t_assoc == full_associative)
	{
		getWritePolicy(argc, argv);
		getReplacePolicy(argc, argv);
	}
	else if (t_assoc == set_associative)
	{
		getWritePolicy(argc, argv);
		getReplacePolicy(argc, argv);
		getLineCountEachSet(argc, argv);
	}

}
