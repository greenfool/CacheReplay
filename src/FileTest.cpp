#include "base.h"
#include <cstring>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// void FileTest(int argc, char* argv[])
// {
//     char filepath[100];
//     ifstream in_file;
//     char address[13];
//     /*cout << "\nPlease input the path and name that you want to test!" << endl;
//     cout << "\n\t C:\\temp\\myfile.trace" << endl;
//     cout << "\n\t myfile.trace" << endl;
//     cin >> filepath;
//     */
//     strcpy(filepath,argv[7]);
//     in_file.open(filepath,ios::in);

//     while(in_file.fail())
//     {
//         cout << "Open ERROR! Please Check the Path and Name, and Input again!" << endl;
//         cin >> filepath;
//         in_file.open(filepath,ios::in);
//     }

// #ifdef OUTPUT
//     int i_line_proceded = 0;
//     ofstream out_put;
//     out_put.open("test.log",ios::out);
// #endif // OUTPUT

//     while(!in_file.eof())
//     {
//         in_file.getline(address,13);
// #ifdef __GNUC__
//         bool __attribute__((unused)) is_success = GetHitNum(address); //in case of the warning of "Wunused-but-set-variable"
// #endif
// #ifndef __GNUC__
//         bool is_success = GetHitNum(address);
// #endif
//         assert(is_success);
// #ifdef OUTPUT
//         i_line_proceded++;
//         out_put << i_line_proceded << endl;
//         cout << address << endl;
// #endif // OUTPUT
//     }

// #ifdef OUTPUT
//     out_put.close();
// #endif // OUTPUT
//     in_file.close();
//     GetHitRate();
// }
#include <iostream>
#include <fstream>
#include <vector>
#include <zlib.h>
#include <cstdio>
#include <filesystem>
#include <string>
#include <algorithm>
#include <sstream>
#include <cstdint> // 用于 uint64_t
#include <cctype> 
#include <iterator>

//using namespace std;
namespace fs = std::filesystem;

// typedef struct pkt_data_used{
// //public
//     //Flags flags;
//     //MemCmd cmd;
//     uint64_t addr;
//     uint32_t taskid;
//     uint16_t requestorid;
//     bool cmdstr;
//     //PacketId id;
//     //RequestPtr req;
//     //uint32_t headerDelay;
//     //uint32_t snoopDelay;
//     //uint32_t payloadDelay;
// //private
//     //PacketDataPtr data;s
//     //bool _isSecure;
//     //unsigned size;
//     //std::vector<bool> bytesValid;
//     //uint8_t _qosValue;
// } pkt_data_used;
typedef struct pkt_data_used_small{
//public
    //Flags flags;
    //MemCmd cmd;
    uint64_t addr;
    //uint32_t taskid;
    //uint16_t requestorid;
    bool cmdstr;
    //PacketId id;
    //RequestPtr req;
    //uint32_t headerDelay;
    //uint32_t snoopDelay;
    //uint32_t payloadDelay;
//private
    //PacketDataPtr data;s
    //bool _isSecure;
    //unsigned size;
    //std::vector<bool> bytesValid;
    //uint8_t _qosValue;
} pkt_data_used_small;

// void readMemtraceFromBinaryFile(const std::string& filename) {
// std::ifstream inputFile(filename, std::ios::binary);

// if (!inputFile) {
// std::cerr << "Error opening file for reading!" << std::endl;
// return;
// }
// char cmdstr;
// unsigned long int addr;
// pkt_data_used pkt;
// while (inputFile.read(reinterpret_cast<char*>(&pkt), sizeof(pkt))) {
//     cmdstr= pkt.cmdstr;
//     addr =pkt.addr;
// //std::cout << "cmdstr:" << pkt.cmdstr << " addr: " << pkt.addr << std::endl;
// }

// inputFile.close();
// }


// bool read_pkt_data(gzFile gz_file, pkt_data_used& data) {
//     int bytes_read = gzread(gz_file, &data, sizeof(pkt_data_used));
//     // 如果读取到的数据与结构体的大小不符，说明文件结束或读取错误
//     if (bytes_read != sizeof(pkt_data_used)) {
//         return false;  // 读取失败或文件结束
//     }
//     return true;
// }
bool read_pkt_data(gzFile gz_file, pkt_data_used_small& data) {
    int bytes_read = gzread(gz_file, &data, sizeof(pkt_data_used_small));
    // 如果读取到的数据与结构体的大小不符，说明文件结束或读取错误
    if (bytes_read != sizeof(pkt_data_used_small)) {
        return false;  // 读取失败或文件结束
    }
    return true;
}
// uint64_t extractNumber(const std::string& folderName) {
//     size_t pos = folderName.find("cpt.");
//     if (pos != std::string::npos && pos + 4 < folderName.size()) {
//         std::string numStr = folderName.substr(pos + 4);
//         return std::stoull(numStr); // 将数字部分转化为无符号 64 位整数
//     }
//     return 0; // 无法解析数字，返回 0
// }

// 函数：检查文件夹名 "cpt.xxxxxx" 中的数字部分
// bool isValidNumber(const std::string& folderName) {
//     size_t pos = folderName.find("cpt.");
//     if (pos != std::string::npos && pos + 4 < folderName.size()) {
//         std::string numStr = folderName.substr(pos + 4); // 提取 "cpt." 后的部分
//         // 检查字符串是否全为数字
//         return std::all_of(numStr.begin(), numStr.end(), ::isdigit);
//     }
//     return false; // 如果不是以 "cpt." 开头或没有数字部分，返回 false
// }

// 辅助函数：判断字符串是否全为数字（非空）
bool isValidNumber(const std::string& s) {
    if (s.empty()) return false;  // 排除空目录名（实际文件系统中罕见）
    // 遍历字符串所有字符，判断是否均为数字（处理符号扩展问题：转换为 unsigned char）
    return std::all_of(s.begin(), s.end(), [](unsigned char c) {
        return std::isdigit(c);
    });
}


void FileTest(int argc, char* argv[])
{
//     for(int filenum=7;filenum<argc;filenum++)
//     {
//     char filepath[100];
//     //ifstream in_file;
//     //char address[13];
//     char cmdstr;
//     unsigned long int addr;
//     pkt_data_used pkt;
//     /*cout << "\nPlease input the path and name that you want to test!" << endl;
//     cout << "\n\t C:\\temp\\myfile.trace" << endl;
//     cout << "\n\t myfile.trace" << endl;
//     cin >> filepath;
//     */
//     strcpy(filepath,argv[filenum]);
//     //in_file.open(filepath,ios::in);
//     // std::ifstream inputFile(filepath, std::ios::binary);
//     gzFile gz_file = gzopen(filepath, "rb");
//     /*while(inputFile.fail())
//     {
//         cout << "Open ERROR! Please Check the Path and Name, and Input again!" << endl;
//         cin >> filepath;
//         std::ifstream inputFile(filepath, std::ios::binary);
//     }*/
//    if(!gz_file)//if(inputFile.fail()) 
//    {
//     std::cout << "cachesim inputfile fail "<<std::endl;
//     return;
//    }

// #ifdef OUTPUT
//     int i_line_proceded = 0;
//     ofstream out_put;
//     out_put.open("test.log",ios::out);
// #endif // OUTPUT

//     while(read_pkt_data(gz_file, pkt))//while(inputFile.read(reinterpret_cast<char*>(&pkt), sizeof(pkt)))
//     {
//         //in_file.getline(address,13);
//         cmdstr= pkt.cmdstr;
//         addr =pkt.addr;
// #ifdef __GNUC__
//         bool __attribute__((unused)) is_success = GetHitNum(cmdstr,addr); //in case of the warning of "Wunused-but-set-variable"
// #endif
// #ifndef __GNUC__
//         bool is_success = GetHitNum(cmdstr,addr);
// #endif
//         assert(is_success);
// #ifdef OUTPUT
//         i_line_proceded++;
//         out_put << i_line_proceded << endl;
//         cout << cmdstr << addr << endl;
// #endif // OUTPUT
//     }

// #ifdef OUTPUT
//     out_put.close();
// #endif // OUTPUT
//     //inputFile.close();
//     gzclose(gz_file);
//     }
    //GetHitRate();
char filepath[100];
strcpy(filepath,argv[7]);
std::vector<fs::path> folders;


// 修改为保留目录全为数字的

    // 遍历文件夹中的所有条目
    // for (const auto& entry : fs::directory_iterator(filepath)) {
    //     if (entry.is_directory()) {
    //         std::string folderName = entry.path().filename().string();
    //         if (folderName.rfind("cpt.", 0) == 0 && isValidNumber(folderName)) {  // 仅保留 cpt. 后是数字的文件夹
    //             folders.push_back(entry.path());
    //         }
    //     }
        // }
    for (const auto& entry : fs::directory_iterator(filepath)) {
            if (entry.is_directory()) {  // 仅处理目录
                std::string folderName = entry.path().filename().string();
                // 仅保留：目录名全为数字的文件夹
                if (isValidNumber(folderName)) {
                    folders.push_back(entry.path());
                }
            }
        }


    // 根据文件夹名中的数字部分进行排序
    // std::sort(folders.begin(), folders.end(), [](const fs::path& a, const fs::path& b) {
    //     return extractNumber(a.filename().string()) < extractNumber(b.filename().string());
    // });


    std::sort(folders.begin(), folders.end(), [](const fs::path& a, const fs::path& b) {
        // 1. 提取两个目录的文件名（纯数字字符串）
        std::string nameA = a.filename().string();
        std::string nameB = b.filename().string();

        // 2. 转换为数值类型（用 unsigned long long 支持超大数字，避免溢出）
        // 注：因之前已通过 isValidNumber 过滤，此处转换不会失败，可省略异常捕获；若需容错可加 try-catch
        unsigned long long numA = std::stoull(nameA);
        unsigned long long numB = std::stoull(nameB);

        // 3. 升序排序（a的数字 < b的数字，则a排在前面）
        return numA < numB;
    });

     for (const auto& folder : folders) {
       // char filepath[100];
    //ifstream in_file;
    //char address[13];
    std::string filepath = folder.string() + "/memtrace.gz";
    bool cmdstr;
    unsigned long int addr;
    uint32_t taskid;
    uint16_t requestorid;
    // pkt_data_used pkt;
    pkt_data_used_small pkt;
    /*cout << "\nPlease input the path and name that you want to test!" << endl;
    cout << "\n\t C:\\temp\\myfile.trace" << endl;
    cout << "\n\t myfile.trace" << endl;
    cin >> filepath;
    */
    // strcpy(filepath,argv[filenum]);
    //in_file.open(filepath,ios::in);
    // std::ifstream inputFile(filepath, std::ios::binary);
    gzFile gz_file = gzopen(filepath.c_str(), "rb");
    /*while(inputFile.fail())
    {
        cout << "Open ERROR! Please Check the Path and Name, and Input again!" << endl;
        cin >> filepath;
        std::ifstream inputFile(filepath, std::ios::binary);
    }*/
   if(!gz_file)//if(inputFile.fail()) 
   {
    std::cout << "cachesim inputfile fail "<<std::endl;
    return;
   }

#ifdef OUTPUT
    int i_line_proceded = 0;
    ofstream out_put;
    out_put.open("test.log",ios::out);
#endif // OUTPUT

    while(read_pkt_data(gz_file, pkt))//while(inputFile.read(reinterpret_cast<char*>(&pkt), sizeof(pkt)))
    {
        //in_file.getline(address,13);
        addr =pkt.addr;
        cmdstr= pkt.cmdstr;
        // taskid = pkt.taskid;
        taskid = 1024; // default value
        // requestorid = pkt.requestorid;
        requestorid = 7; // default value
        //std::cout << "cmd:" << cmdstr <<" " << "addr:"<<addr<<" "<<"taskid:" <<taskid<< " "<<"requestorid:"<<requestorid<<std::endl;
#ifdef __GNUC__
        bool __attribute__((unused)) is_success = GetHitNum(cmdstr,addr,taskid,requestorid); //in case of the warning of "Wunused-but-set-variable"
#endif
#ifndef __GNUC__
        bool is_success = GetHitNum(cmdstr,addr,taskid,requestorid);
#endif
        assert(is_success);
#ifdef OUTPUT
        i_line_proceded++;
        out_put << i_line_proceded << endl;
        cout << cmdstr << addr << endl;
#endif // OUTPUT
    }

#ifdef OUTPUT
    out_put.close();
#endif // OUTPUT
    //inputFile.close();
    gzclose(gz_file);

    //int bit_range = 60 - bit_tag;  // Calculate the bit range
    std::string temp_dir = folder.string() + "/result_csize" + std::to_string(i_cache_size)+"_clinesize"+std::to_string(i_cache_line_size)+"_assoc"+std::to_string(i_cache_set)+".txt";
	std::ofstream outfile(temp_dir);
    if (!outfile) {
        std::cerr << "无法打开文件 result.txt" << std::endl;
    }
    // 		for (int i = 0; i < i_num_line; ++i) {
	// 		outfile << cache_item[i] <<std::endl;
    //         outfile <<taskid_item[i] <<std::endl;
    //         outfile<<requestorid_item[i]<<std::endl;


    // //             if (cache_item[i][63] == 1 && cache_item[i][62] == 1) {
    // //             // 计算从第 60 位到第 14 位的无符号数
    // //             uint64_t value = 0;
    // //             for (int j = 60; j >= 14; --j) {
    // //                 value = (value << 1) | cache_item[i][j];
    // //             }
    // //             outfile << value << std::endl;
    // //         } else {
    // //             // 不满足条件时输出 18446744073709551615
    // //             outfile << "18446744073709551615" << std::endl;
    // // }
	// 	}

        for(int lx_set=0;lx_set<i_num_set;lx_set++) //第几个 set
        {
            std::vector<std::pair<int, int>> indexedArr(i_cache_set);
            for(int lx_line=0;lx_line<i_cache_set;lx_line++)    // set 里面的第几个 line
            {
                int i= lx_set*i_cache_set + lx_line;
                indexedArr[lx_line] = std::make_pair(LRU_priority[i], lx_line);
            }
            std::sort(indexedArr.begin(), indexedArr.end(), 
            [](const auto& a, const auto& b) {
                return a.first < b.first;
            });
            std::vector<int> ranks(i_cache_set, 0);
            for (int i = 0; i < i_cache_set; ++i) {
                int originalIndex = indexedArr[i].second;
                ranks[originalIndex] = i + 1;  // 排名从1开始
        }
        for(int lx_line=0;lx_line<i_cache_set;lx_line++)    // set 里面的第几个 line
            {
            int i= lx_set*i_cache_set + lx_line;
        	outfile << cache_item[i] <<std::endl;
            outfile << taskid_item[i] <<std::endl;
            outfile << requestorid_item[i]<<std::endl;
            outfile << ranks[lx_line] <<std::endl;
        }
    }
    // 关闭文件
    outfile.close();
}
}
