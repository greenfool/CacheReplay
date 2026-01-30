#include "base.h"

using namespace std;

void CreateCache()
{
    temp = i_num_line;
    std::cout << temp <<std::endl;
#ifndef NDEBUG

    for(i=0; i<100; i++)
    {
        cout << cache_item[i] << endl;
    }

#endif // NDEBUG

    for(i=0; i<temp; i++)
    {
        cache_item[i][63] = true;
    }

#ifndef NDEBUG

    for(i=0; i<100; i++)
    {
        cout << cache_item[i] << endl;
    }

#endif // NDEBUG
}
