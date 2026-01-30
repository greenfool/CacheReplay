#include "base.h"

int main(int argc, char* argv[])
{
	//char ch = '\0';
// 循环使用
/*
	do
	{
		InitVariables();
		GetInput(argc,argv); // get input information
		CalcInfo();
		CreateCache();
		FileTest(argc,argv);
		PrintOutput(); // output the result
		//
	std::ofstream outfile("result.txt");
    if (!outfile) {
        std::cerr << "无法打开文件 result.txt" << std::endl;
        return 1;
    }

    // 将数组中的所有 bitset 写入文件
    for (int i = 0; i < MAX_CACHE_LINE; ++i) {
        outfile << "cache_item[" << i << "] = " << cache_item[i] << std::endl;
    }

    // 关闭文件
    outfile.close();
		//
		std::cout << "Continue/Exit(C/E)" << std::endl;
		std::cin >> ch;
	} while ((ch != 'e') && (ch != 'E'));
*/

// 一次
		InitVariables();
		std::cout<<"getinput"<<std::endl;
		GetInput(argc,argv); // get input information
		std::cout<<"calcinfo"<<std::endl;
		CalcInfo();
		std::cout<<"createcache"<<std::endl;
		CreateCache();
		std::cout<<"filetest"<<std::endl;
		FileTest(argc,argv);
		//PrintOutput(); // output the result
		//
	// std::string temp_dir = "/home/lixu/result_csize";
	// temp_dir +="new_"+std::to_string(i_cache_size)+"_clinesize"+std::to_string(i_cache_line_size)+"_assoc"+std::to_string(i_cache_set)+".txt";
	// std::ofstream outfile(temp_dir);
    // if (!outfile) {
    //     std::cerr << "无法打开文件 result.txt" << std::endl;
    //     return 1;
    // }

    // // // 将数组中的所有 bitset 写入文件
    // // for (int i = 0; i < MAX_CACHE_LINE; ++i) {
    // //     outfile << "cache_item[" << i << "] = " << cache_item[i] << std::endl;
    // // }

	//     // 将数组中的所有 bitset 写入文件
	// 	for (int i = 0; i < MAX_CACHE_LINE; ++i) {
	// 		outfile << cache_item[i] << std::endl;
	// 	}

    // // 关闭文件
    // outfile.close();
		//
		//std::cout << "Continue/Exit(C/E)" << std::endl;
		//std::cin >> ch;
	
	return 0;
}
