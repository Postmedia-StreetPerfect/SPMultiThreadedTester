// SPMultiThreadedTester.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <chrono>
#include <thread>

#include "SimpleLogger.h"
#include "CsvFileQueue.h"
#include "SPClient.h"

// one of these macros must be defined in the project/global level
// SP_CLIENT_LPC    - local database (connect/disconnect)
// SP_CLIENT_SPC    - network session (connect/disconnect)
// SP_CLIENT_XPC    - mutilthread non-session network 

// for SPC and XPC
#define SP_CONSTR "ServiceAddress=localhost;ServicePort=1330;ServiceNetworkTimeout=8;"

// for local LPC connections, we can point to a valid StreetPerfectAddressAccuracy.Ini OR create a key=value pair connection string
// minimum required is DatabaseName=<path to StreetPerfect_Std.dbz> and your UserLicenseKey
// , in this case the key is in the environment as sp_license and uses std:format to add it
#define SP_LPC_CONSTR "DatabaseName=C:\\Projects\\StreetPerfect\\StreetPerfect\\_DatabaseFiles\\Canadian\\StreetPerfect_Std.dbz;UserLicenseKey={};"
enum SP_Functions {sp_parse=1, sp_correct, sp_fetch, sp_format, sp_functions_num};

bool TestClient(const int thread_num=10);
int CorrectTask(int taskId, const char* options);
int ParseTask(int taskId, const char* options);


void RunThreads(const int thread_num, const char* options, int (*func)(int, const char*));
SimpleLogger logger;
CsvFileQueue CsvQueue;
const char* g_sp_license = nullptr;
using namespace sp;

int main(int argc, char* argv[])
{
    logger.printf(SimpleLogger::blue, "Bill's mutil-threaded StreetPerfect native client tester, Nov 24 2026");
    auto start = std::chrono::steady_clock::now();
    bool ok = false;
  
    g_sp_license = std::getenv("sp_license");

    ok = TestClient(1);
    //if (ok) ok = TestLpcClient(); // run again - checks that previous Connect/Disconnect worked for LPC/SPC

    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    logger.printf("Completed elapsed time: %ld ms", duration.count());

    return !ok;
}

bool TestClient(const int thread_num)
{
    logger.printf("TestLpcClient() called");
    if (CsvQueue.Open("CP_CertsSampleData.txt")) {
        CsvQueue.GetRow(); // read the sample data file header
    }

#ifdef SP_CLIENT_XPC
    // no connect/disconnect required
    RunThreads(thread_num, SP_CONSTR, CorrectTask);
    return true;
#else

#ifdef SP_CLIENT_LPC
    std::string constr = std::format(SP_LPC_CONSTR, g_sp_license);
#else
    std::string constr = SP_CONSTR;
#endif



    ConnectionResponse con_resp = StreetPerfectNativeClient::Connect(constr.c_str());
    logger.printf(con_resp.ok() ? SimpleLogger::color::def : SimpleLogger::color::red
        , "StreetPerfectConnect returned = %d, flag= %s, msg= %s", con_resp.ret, con_resp.status_flag.c_str(), con_resp.status_messages.c_str());

    if (con_resp.ok()) 
    {
        RunThreads(thread_num, "", CorrectTask);
    }

    // call disconnect even if Connect returns error
    ConnectionResponse con_resp2 = StreetPerfectNativeClient::Disconnect();
    logger.printf("StreetPerfectDisconnect returned = %d, flag= %s, msg= %s", con_resp2.ret, con_resp2.status_flag.c_str(), con_resp2.status_messages.c_str());

    return con_resp.ok();
#endif
}


void RunThreads(const int thread_num, const char* options, int (*func)(int, const char* ))
{
    std::thread *threads = new std::thread[thread_num];
    for (int task = 0; task < thread_num; task++) {
        threads[task] = std::thread(func, task, options);
    }
    for (int task = 0; task < thread_num; task++) {
        if (threads[task].joinable())
        {
            threads[task].join();
        }
    }
    delete[] threads;
}


int _ProcessTask(SP_Functions sp_funct, int taskId, const char* options);

int CorrectTask(int taskId, const char* options)
{
    return _ProcessTask(SP_Functions::sp_correct, taskId, options);
}

int ParseTask(int taskId, const char* options)
{
    return _ProcessTask(SP_Functions::sp_parse, taskId, options);
}

int FetchTask(int taskId, const char* options)
{
    return _ProcessTask(SP_Functions::sp_fetch, taskId, options);
}


int _ProcessTask(SP_Functions sp_funct, int taskId, const char *options)
{
    logger.printf("LpcTask() called with taskId: %d", taskId);
	
    int rows_read = 0;
    std::vector<std::string> row;
    do {
        row = CsvQueue.GetRow();
        if (!row.empty())
        {
            caAddressRequest req;

            // sample data row== ROW_NUM,ADDRESSID,DESC,ADDRESS_1,CITY,PROVINCE,POSTAL_CODE
            if (row.size() > 6) {
                req.recipient = row[2];
                req.address_line = row[3];
                req.city = row[4];
                req.province = row[5];
                req.postal_code = row[6];

                req.options = options;
                SimpleLogger::color c;
                if (sp_funct == sp_parse)
                {
                    caParseResponse parse_resp = StreetPerfectNativeClient::caParseAddress(req);
                    c = parse_resp.ok() ? SimpleLogger::green : SimpleLogger::red;
                    logger.printf(c, "thread: %d, row: %s, Parse addr: %s, ret= %d, flag= %s, msg= %s"
                        , taskId, row[0].c_str(), req.address_line.c_str(), parse_resp.ret, parse_resp.status_flag.c_str(), parse_resp.status_messages.c_str());
                }
                else if (sp_funct == sp_correct)
                {
                    caCorrectionResponse resp = StreetPerfectNativeClient::caCorrectAddress(req);
                    c = resp.ok() ? SimpleLogger::green : SimpleLogger::red;
                    logger.printf(c, "thread: %d, row: %s, Correct addr: %s, ret= %d, flag= %s, msg= %s"
                        , taskId, row[0].c_str(), req.address_line.c_str(), resp.ret, resp.status_flag.c_str(), resp.status_messages.c_str());
                }
                else if (sp_funct == sp_fetch)
                {
                    caFetchAddressRequest freq;
                    freq.options= options;
                    freq.postal_code = req.postal_code;
                    freq.street_number = 0; // need to parse first
                    caFetchAddressResponse resp = StreetPerfectNativeClient::caFetchAddress(freq);
                    c = resp.ok() ? SimpleLogger::green : SimpleLogger::red;
                    logger.printf(c, "thread: %d, row: %s, Correct addr: %s, ret= %d, flag= %s, msg= %s"
                        , taskId, row[0].c_str(), req.address_line.c_str(), resp.ret, resp.status_flag.c_str(), resp.status_messages.c_str());
                }
                else if (sp_funct == sp_format)
                {
                }
                else {
                    logger.printf(SimpleLogger::red, "_ProcessTask, unknown SP function id: %d", sp_funct);
                }
            }
            else if (row.size() > 0) {
                logger.printf("row: %s, missing columns (corrupted?)", row[0].c_str());
            }
            else {
                logger.printf("empty row! (can't happen?) ");
            }

            rows_read++;
        }
    } 
    while (!row.empty());

    logger.printf("LpcTask() completed for taskId: %d, %d rows read", taskId, rows_read);
	return 0;
}


