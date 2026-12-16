//#include <winsock2.h>
//#include <windows.h>
#include <iostream>
#include <fstream>
#include <list>
#include <vector>
#include <algorithm>
#include <time.h>
//#include <wchar.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unordered_set>
#include "dataStructure.h"
#include "dataProc.h"
#include "shareSelect.h"
#include "shareRaisingLtdPre.h"
#include "dataLineProc.h"
#include "readGuBen.h"
#include "readZhangTing.h"
#include "getLimitUpInfo.h"
#include "shareDef.h"
#include "tdxCfgModify.h"
#include "autoShareBuy.h"
#include "SpreadSheet.h"
#include "excelRdWt.h"
#include <BasicExcel.hpp>
using namespace YExcel;

using namespace std;
using namespace DATAPROC;
using namespace GUBEN;
using namespace ZHANGTING;
using namespace GETLIMITUPINFO;
using namespace SHAREDEF;
using namespace TDXCFGMODIFY;
using namespace AUTOSHAREBUY;
using namespace EXCELREADWRITE;

char configFileName[] = "D:/share/config.txt";
char resultFileName[30] = "D:/share/result.txt";
char preFileName[] = "D:/share/searchPre.txt";
char buyFileName[] = "D:/share/buyShare.txt";
char zhangTingConfigFileName[] = "D:/share/zhangTingConfig.txt";


bool compZiJin(const ZIJIN_t& a, const ZIJIN_t& b) {
	return a.jingLiuRu > b.jingLiuRu;
}

bool compZiJinFuseJingLiuRu(const PROPERTY_t& a, const PROPERTY_t& b) {
	return a.zhongDanLiuRuBiLiuTong > b.zhongDanLiuRuBiLiuTong;
}

bool compZiJinFuseDaDanJingE(const PROPERTY_t& a, const PROPERTY_t& b) {
	return a.zhuLiJingE > b.zhuLiJingE;
}
/*
void propertyVecChuBubbleSort(vector<PROPERTY_t> &propertyVec)
{
	int n = propertyVec.size();
	for (int i = 0; i < n - 1; i++)
	{
		for (int j = n - 1; j >= i + 1; j--)
		{
			if (propertyVec[j - 1].zongLiuChuBiLiuTong < propertyVec[j].zongLiuChuBiLiuTong)
			{
				PROPERTY_t temp = propertyVec[j - 1];
				propertyVec[j - 1] = propertyVec[j];
				propertyVec[j] = temp;
			}
		}
	}
}
void propertyVecRuBubbleSort(vector<PROPERTY_t> &propertyVec)
{
	int n = propertyVec.size();
	for (int i = 0; i < n - 1; i++)
	{
		for (int j = n - 1; j >= i + 1; j--)
		{
			if (propertyVec[j - 1].zongLiuRuBiLiuTong < propertyVec[j].zongLiuRuBiLiuTong)
			{
				PROPERTY_t temp = propertyVec[j - 1];
				propertyVec[j - 1] = propertyVec[j];
				propertyVec[j] = temp;
			}
		}
	}
}
//出现isfinite值，导致排序区域中断
void propertyVecDaDanBubbleSort(vector<PROPERTY_t> &propertyVec)
{
	int n = propertyVec.size();
	for (int i = 0; i < n - 1; i++)
	{
		for (int j = n - 1; j >= i + 1; j--)
		{
			if (propertyVec[j - 1].zongLiuRuBiZuoRiZongJinE < propertyVec[j].zongLiuRuBiZuoRiZongJinE)
			{
				PROPERTY_t temp = propertyVec[j - 1];
				propertyVec[j - 1] = propertyVec[j];
				propertyVec[j] = temp;
			}
		}
	}
}
*/

float huanShouMax = 25.0F;
float liangBiMin = 1.2F;
float liangBiMax = 6.0F;
float zhuLiJingLiangMin = 0.08F;
float daDanJingEBMin = 0.08F;
float vectorSize = 500;

void main()
{
	vector<guBen_t> guBenVec;

	int flag_guXinZhengShu = 0;

	//结果code保存
	std::vector<std::string> resultSet;
	resultSet.reserve(vectorSize);

	//板块排序code保存
	std::vector<std::string> resultSetBlock;
	resultSetBlock.reserve(vectorSize);

	//创业板排序code保存
	std::vector<std::string> chuangyebanSetBlock;
	chuangyebanSetBlock.reserve(vectorSize);

	//昨日涨停今日竞价符合标准 code保存
	std::vector<std::string> ztPreMeetSetBlock;
	ztPreMeetSetBlock.reserve(vectorSize);
	std::vector<PROPERTY_t> resultVecZtPreMeet;
	resultVecZtPreMeet.reserve(vectorSize);

	// 竞价大成交大垫单
	vector<PROPERTY_t> jingJiaBigMeetVector;
	jingJiaBigMeetVector.reserve(vectorSize);

	//未板高开股
	std::vector<std::string> resultSetWbgk;
	resultSetWbgk.reserve(vectorSize);
	std::vector<PROPERTY_t> resultVecWbgk;
	resultVecWbgk.reserve(vectorSize);

	//用于excel显示
	vector<PROPERTY_t> propertyAnalyVecBlock;
	propertyAnalyVecBlock.reserve(vectorSize);

	// 保存板块排名第一的股票
	std::vector<PROPERTY_t> proBanKuaiFirstVec;
	proBanKuaiFirstVec.reserve(vectorSize);

	// cfg file
	FILE* cfgFp;
	cfgFp = fopen(configFileName, "rt");
	if (NULL == cfgFp)
	{
		printf("Open config file failed!\n");
		return;
	}
	char guBenFileName[100];
	char ddeFileName[100], zijinName[100], zhuliFileName[100], zhangfuFileName[100], zhangtingFileName[100], zhangtingFileNameToday[100];
	char zhangtingFileName2Pre[100];
	char zhangtingFileName3Pre[100];
	char zhangtingFileName4Pre[100];
	char date[20], path[100];
	char dataPre[20];
	char data2Pre[20];
	char data3Pre[20];
	char data4Pre[20];
	char dataPreJingJiaFileName[100];
	char dataPre2JingJiaFileName[100];
	char dataPre3JingJiaFileName[100];
	memset(date, 0, sizeof(date));
	memset(path, 0, sizeof(path));
	memset(dataPre, 0, sizeof(dataPre));
	memset(data2Pre, 0, sizeof(data2Pre));
	memset(data3Pre, 0, sizeof(data3Pre));
	memset(dataPreJingJiaFileName, 0, sizeof(dataPreJingJiaFileName));
	memset(dataPre2JingJiaFileName, 0, sizeof(dataPre2JingJiaFileName));
	memset(dataPre3JingJiaFileName, 0, sizeof(dataPre3JingJiaFileName));
	int fileIndex, ddeSelectCount, zijinSelectCount, zhuliSelectCount;

	int itemNum = 0;
	vector<std::string> strVec;
	while (fgets(lineDateBuf, lineDataLen, cfgFp) != NULL)
	{
		std::string str = lineDateBuf;
		strVec.push_back(str);

		memset(lineDateBuf, 0, lineDataLen);

		itemNum++;
	}
	int strIdx = 0;
	int cpyLen = strVec[strIdx].length() - 1; // -1 去掉换行符
	strncpy(date, strVec[strIdx++].c_str(), cpyLen);

	fileIndex = atoi(strVec[strIdx++].c_str());

	cpyLen = strVec[strIdx].length() - 1; // -1 去掉换行符
	strncpy(path, strVec[strIdx++].c_str(), cpyLen);

	// result file name
	memset(resultFileName, 0, sizeof(resultFileName));
	strcpy(resultFileName, path);
	cpyLen = strVec[strIdx].length() - 1; // -1 去掉换行符
	strncat(resultFileName, strVec[strIdx++].c_str(), cpyLen);

	ddeSelectCount = atoi(strVec[strIdx++].c_str());
	zijinSelectCount = atoi(strVec[strIdx++].c_str());
	zhuliSelectCount = atoi(strVec[strIdx++].c_str());

	huanShouMax = atof(strVec[strIdx++].c_str());
	liangBiMin = atof(strVec[strIdx++].c_str());
	liangBiMax = atof(strVec[strIdx++].c_str());
	zhuLiJingLiangMin = atof(strVec[strIdx++].c_str());
	daDanJingEBMin = atof(strVec[strIdx++].c_str());

	cpyLen = strVec[strIdx].length() - 1; // -1 去掉换行符
	strncpy(data4Pre, strVec[strIdx++].c_str(), cpyLen);
	strncpy(data3Pre, strVec[strIdx++].c_str(), cpyLen);
	strncpy(data2Pre, strVec[strIdx++].c_str(), cpyLen);
	strncpy(dataPre, strVec[strIdx++].c_str(), cpyLen);

	//提取需要分析的名称
	int analyseNum = itemNum - strIdx;
	vector<analyseCode_t> analyseVec;
	analyseVec.reserve(analyseNum);
	vector<analyseCode_t> limitTodayVec;
	limitTodayVec.reserve(analyseNum);
	vector<analyseCode_t> limit2PreVec;
	limit2PreVec.reserve(analyseNum);
	vector<analyseCode_t> limit3PreVec;
	limit3PreVec.reserve(analyseNum);
	vector<analyseCode_t> limit4PreVec;
	limit4PreVec.reserve(analyseNum);
	for (int i = strIdx; i < itemNum; i++)
	{
		char tempBuf[20];
		memset(tempBuf, 0, sizeof(tempBuf));
		int cpyLen = strVec[strIdx].length() - 1; // -1 去掉换行符
		strncpy(tempBuf, strVec[strIdx++].c_str(), cpyLen);
		analyseCode_t anaCode;
		strcpy(anaCode.code, tempBuf);
		string strTemp = tempBuf;
		if (strTemp.length() > 0)
		{
			analyseVec.push_back(anaCode);
		}
	}
	vector<analyseCode_t> independentAnalyVec = analyseVec;

	fclose(cfgFp);

	//result file
	FILE* rstFp;
	string strFileName = resultFileName;
	string subName = strFileName.substr(9, 9);
	int ztfpFlag = 0;
	if (0 != strcmp(subName.c_str(), "result_zt"))
	{
		rstFp = fopen(resultFileName, "at+");
	}
	else
	{
		// 连续分析时如果保存文件会很大
		rstFp = fopen(resultFileName, "at+");//w
		ztfpFlag = 1;
	}
	if (NULL == rstFp)
	{
		printf("Open result file failed!\n");
		return;
	}

	ExcelRwC excelReadWrite(ztfpFlag);

	// out file name
	char outFile[20], outIdx[20];
	strcpy(outFile, date);
	strcat(outFile, _itoa(fileIndex, outIdx, 10)); // 10进制
	fprintf(rstFp, "%s\n", outFile);

	//shareRaisingLtdPre(preFileName, date, path, 3);

	vector<vector<DDE_t>> dde;
	vector<vector<ZIJIN_t>> zijin;
	vector<vector<ZHULI_t>> zhuli;
	vector<vector<ZHANGFU_t>> zhangfu;
	vector<vector<PROPERTY_t>> propertyV;
	vector<vector<ZIJIN_t>> zijinJingLiuRu;
	vector<vector<PROPERTY_t>> propertyVecJingLiuRu;
	vector<ZHANGFU_t> preJingJiazhangfu;
	vector<ZHANGFU_t> pre2JingJiazhangfu;
	vector<ZHANGFU_t> pre3JingJiazhangfu;

	int fileSize = (fileIndex > 1) ? fileIndex : 1;
	dde.resize(fileSize);
	zijin.resize(fileSize);
	zhuli.resize(fileSize);
	zhangfu.resize(fileSize);
	propertyV.resize(fileSize);
	zijinJingLiuRu.resize(fileSize);
	propertyVecJingLiuRu.resize(fileSize);

	//提取前一日数据
	vector<PROPERTY_t> propertyAnalyVecPre;
	//前一日涨停数据
	vector<zhangTing_t> zhangTingVecPre;
	zhangTingVecPre.clear();
	//前2日涨停数据
	vector<zhangTing_t> zhangTingVec2Pre;
	zhangTingVec2Pre.clear();
	//前3日涨停数据
	vector<zhangTing_t> zhangTingVec3Pre;
	zhangTingVec3Pre.clear();
	//前4日涨停数据
	vector<zhangTing_t> zhangTingVec4Pre;
	zhangTingVec4Pre.clear();
	//今日涨停数据
	vector<zhangTing_t> zhangTingVecToday;
	zhangTingVecToday.clear();
	//只进行竞价数据比较
	//if(1 >= fileIndex)
	{
		zhuLiJingLiangMin = 2.0;

		fileNameCat(ddeFileName,
			zijinName,
			zhuliFileName,
			zhangfuFileName,
			zhangtingFileName,
			guBenFileName,
			dataPreJingJiaFileName,
			path,
			dataPre);

		//增加前2日竞价文件读取，比较连板股的竞价金额
		strcpy(dataPre2JingJiaFileName, path);
		strcat(dataPre2JingJiaFileName, "zhangfu_");
		strcat(dataPre2JingJiaFileName, data2Pre);
		strcat(dataPre2JingJiaFileName, ".txt");

		//增加前3日竞价文件读取，比较连板股的竞价金额
		strcpy(dataPre3JingJiaFileName, path);
		strcat(dataPre3JingJiaFileName, "zhangfu_");
		strcat(dataPre3JingJiaFileName, data3Pre);
		strcat(dataPre3JingJiaFileName, ".txt");

		readGuBenFile(guBenFileName, guBenVec);

		memset(zhangtingFileNameToday, 0, sizeof(zhangtingFileNameToday));
		strcpy(zhangtingFileNameToday, path);
		strcat(zhangtingFileNameToday, "zhangting_");
		strncat(zhangtingFileNameToday, date, 8);
		strcat(zhangtingFileNameToday, ".txt");

		memset(zhangtingFileName2Pre, 0, sizeof(zhangtingFileName2Pre));
		strcpy(zhangtingFileName2Pre, path);
		strcat(zhangtingFileName2Pre, "zhangting_");
		strncat(zhangtingFileName2Pre, data2Pre, 8);
		strcat(zhangtingFileName2Pre, ".txt");

		memset(zhangtingFileName3Pre, 0, sizeof(zhangtingFileName3Pre));
		strcpy(zhangtingFileName3Pre, path);
		strcat(zhangtingFileName3Pre, "zhangting_");
		strncat(zhangtingFileName3Pre, data3Pre, 8);
		strcat(zhangtingFileName3Pre, ".txt");

		memset(zhangtingFileName4Pre, 0, sizeof(zhangtingFileName4Pre));
		strcpy(zhangtingFileName4Pre, path);
		strcat(zhangtingFileName4Pre, "zhangting_");
		strncat(zhangtingFileName4Pre, data4Pre, 8);
		strcat(zhangtingFileName4Pre, ".txt");

		//vector<DDE_t> dde;
		//readDdeFile(ddeFileName, dde[0]);
		//vector<ZIJIN_t> zijin;
		readZijinFile(zijinName, zijin[0]);
		//vector<ZHULI_t> zhuli;
		readZhuliFile(zhuliFileName, zhuli[0]);

		int cnt_int = atoi(date);
		if (cnt_int > 20180525)
		{
			//vector<ZHANGFU_t> zhangfu;
			readZhangfuFile(zhangfuFileName, zhangfu[0]);
			readZhangfuFile(dataPreJingJiaFileName, preJingJiazhangfu);
			readZhangfuFile(dataPre2JingJiaFileName, pre2JingJiazhangfu);
			readZhangfuFile(dataPre3JingJiaFileName, pre3JingJiazhangfu);
		}

		//if (20210831 > cnt_int)
		{
			//提取昨日涨停code
			readZhangTingFile(zhangtingFileName, zhangTingVecPre);
			getZhangTingCode(zhangTingVecPre, analyseVec);

			//提取今日涨停code
			readZhangTingFile(zhangtingFileNameToday, zhangTingVecToday);
			getZhangTingCode(zhangTingVecToday, limitTodayVec);

			//提取前2日涨停code
			readZhangTingFile(zhangtingFileName2Pre, zhangTingVec2Pre);
			getZhangTingCode(zhangTingVec2Pre, limit2PreVec);

			//提取前3日涨停code
			readZhangTingFile(zhangtingFileName3Pre, zhangTingVec3Pre);
			getZhangTingCode(zhangTingVec3Pre, limit3PreVec);

			//提取前4日涨停code
			readZhangTingFile(zhangtingFileName4Pre, zhangTingVec4Pre);
			getZhangTingCode(zhangTingVec4Pre, limit4PreVec);
		}
		/*else
		{
			//提取昨日涨停code
			readZhangTingFile_THS(zhangtingFileName, zhangTingVecPre);
			getZhangTingCode(zhangTingVecPre, analyseVec);

			//提取今日涨停code
			readZhangTingFile_THS(zhangtingFileNameToday, zhangTingVecToday);
			getZhangTingCode(zhangTingVecToday, limitTodayVec);
		}*/


		shareParaFuse(dde[0], zijin[0], zhuli[0], zhangfu[0], preJingJiazhangfu, guBenVec, propertyV[0], analyseVec, propertyAnalyVecPre);
		//chooseAnalyzeProperty(propertyV[0], analyseVec, propertyAnalyVecPre);
		propertyAnalyVecPre = propertyV[0];
	}

	//用于zhuLiJingLiangMin，不用每次进行修改
	if ((fileIndex > 1) && (fileIndex < 5))
	{
		zhuLiJingLiangMin = float(fileIndex) / float(10.0);
	}

	kaiPanSummary_t summary;
	for (int iFile = fileIndex; iFile >= 0; iFile--)
	{
		char indexString[5];
		_itoa(iFile, indexString, 10);

		char dateNow[15];
		strcpy(dateNow, date);
		strcat(dateNow, indexString);

		fileNameCat(ddeFileName,
			zijinName,
			zhuliFileName,
			zhangfuFileName,
			zhangtingFileName,
			guBenFileName,
			dataPreJingJiaFileName,
			path,
			dateNow);

		// 获取股性评分区间的flag
		{
			int cnt_int = 0, cnt_num = 0;
			for (int i = 0;zhangfuFileName[i] != '\0';++i) //当a数组元素不为结束符时.遍历字符串a.
			{
				if (zhangfuFileName[i] >= '0' && zhangfuFileName[i] <= '9') //如果是数字.
				{
					cnt_num++;
					cnt_int *= 10;
					cnt_int += zhangfuFileName[i] - '0'; //数字字符的ascii-字符'0'的ascii码就等于该数字.
					if (cnt_num >= 8) //取8位数字进行判断20180522
					{
						break;
					}
				}
			}
			if ((cnt_int >= 20201118) && (cnt_int <= 20211123))
			{
				flag_guXinZhengShu = 1;
			}
		}

		int vecIndex = fileIndex - iFile;
		//vector<DDE_t> dde;
		//readDdeFile(ddeFileName, dde[vecIndex]);
		//vector<ZIJIN_t> zijin;
		bool zijinFileFlag = readZijinFile(zijinName, zijin[vecIndex]);
		vector<ZIJIN_t > ziinDaDanJingE = zijin[vecIndex];
		//std::sort(ziinDaDanJingE.begin(), ziinDaDanJingE.end(), compZiJin);
		//vector<ZHULI_t> zhuli;
		bool zhuliFileFlag = readZhuliFile(zhuliFileName, zhuli[vecIndex]);

		int cnt_int = atoi(date);
		if (cnt_int > 20180525)
		{
			//vector<ZHANGFU_t> zhangfu;
			readZhangfuFile(zhangfuFileName, zhangfu[vecIndex]);
		}

		vector<PROPERTY_t> propertyAnalyVec;
		if (true == zhuliFileFlag)
		{
			shareParaFuse(dde[vecIndex], ziinDaDanJingE, zhuli[vecIndex], zhangfu[vecIndex], preJingJiazhangfu, guBenVec, propertyV[vecIndex], analyseVec, propertyAnalyVec);
		}
		else
		{
			shareParaFuseWithoutZhuli(ziinDaDanJingE, zhangfu[vecIndex], preJingJiazhangfu, guBenVec, propertyV[vecIndex], analyseVec, propertyAnalyVec);
		}

		//根据实际流通计算其他参数
		calculateOtherPara(rstFp, propertyV[vecIndex], propertyAnalyVecPre, zhangTingVecPre);

		// 提取前2交易日的开盘价和收盘价
		if (0 < pre2JingJiazhangfu.size())
		{
			vector<PROPERTY_t>::iterator proIter = propertyV[vecIndex].begin();
			while (proIter != propertyV[vecIndex].end())
			{
				vector<ZHANGFU_t>::iterator zfIter = pre2JingJiazhangfu.begin();
				while (zfIter != pre2JingJiazhangfu.end())
				{
					char codeTemp[10];
					memset(codeTemp, 0, sizeof(codeTemp));

					if (6 == strlen(zfIter->code))
					{
						char* pCode = proIter->code;
						strncpy(codeTemp, &pCode[2], 6);
					}
					else
					{
						strcpy(codeTemp, proIter->code);
					}

					if (0 == strcmp(codeTemp, zfIter->code))
					{
						proIter->pre2XianJia = zfIter->xianJia;
						proIter->pre2KaiPan = zfIter->kaiPan;
						proIter->pre2ZhangFu = zfIter->zhangFu;
						break;
					}
					++zfIter;
				}
				++proIter;
			}
		}

		// 提取前3交易日的开盘价和收盘价		
		if (0 < pre3JingJiazhangfu.size())
		{
			vector<PROPERTY_t>::iterator proIter = propertyV[vecIndex].begin();
			while (proIter != propertyV[vecIndex].end())
			{
				vector<ZHANGFU_t>::iterator zfIter = pre3JingJiazhangfu.begin();
				while (zfIter != pre3JingJiazhangfu.end())
				{
					char codeTemp[10];
					memset(codeTemp, 0, sizeof(codeTemp));

					if (6 == strlen(zfIter->code))
					{
						char* pCode = proIter->code;
						strncpy(codeTemp, &pCode[2], 6);
					}
					else
					{
						strcpy(codeTemp, proIter->code);
					}

					if (0 == strcmp(codeTemp, zfIter->code))
					{
						proIter->pre3XianJia = zfIter->xianJia;
						proIter->pre3KaiPan = zfIter->kaiPan;
						proIter->pre3ZhangFu = zfIter->zhangFu;
						break;
					}
					++zfIter;
				}
				++proIter;
			}
		}

		vector<PROPERTY_t>& propertyAnalyVecForSort = propertyV[vecIndex];
		// sort for zijinChuIdx
		{
			struct zongLiuChuBiLiuTong_t {
				bool operator() (const PROPERTY_t& a, const PROPERTY_t& b) { return (a.zongLiuChuBiLiuTong > b.zongLiuChuBiLiuTong); }
			} zongLiuChuBiLiuTong_c;

			std::sort(propertyAnalyVecForSort.begin(), propertyAnalyVecForSort.end(), zongLiuChuBiLiuTong_c);
			//propertyVecChuBubbleSort(propertyAnalyVecForSort);
			vector<PROPERTY_t>::iterator proIter = propertyAnalyVecForSort.begin();
			int ziJinIndex = 1;
			while (proIter != propertyAnalyVecForSort.end())
			{
				proIter->zijinChuIdx = ziJinIndex++;
				++proIter;
			}
		}
		// sort for liuRuBiZuoRiChengJiaoIdx
		{
			struct myclass {
				bool operator() (const PROPERTY_t& a, const PROPERTY_t& b) { return (a.zongLiuRuBiZuoRiZongJinE > b.zongLiuRuBiZuoRiZongJinE); }
			} liuRuBiZuoRiChengJiao;
			//propertyVecDaDanBubbleSort(propertyAnalyVecForSort);
			std::sort(propertyAnalyVecForSort.begin(), propertyAnalyVecForSort.end(), liuRuBiZuoRiChengJiao);
			vector<PROPERTY_t>::iterator proIter = propertyAnalyVecForSort.begin();
			int ziJinIndex = 1;
			while (proIter != propertyAnalyVecForSort.end())
			{
				proIter->liuRuBiZuoRiChengJiaoIdx = ziJinIndex++;
				++proIter;
			}
		}
		// sort for zijinIndex
		{
			struct myclass {
				bool operator() (const PROPERTY_t& a, const PROPERTY_t& b) { return (a.zongLiuRuBiLiuTong > b.zongLiuRuBiLiuTong); }
			} neiWaiPanBiLiuTongGu;

			std::sort(propertyAnalyVecForSort.begin(), propertyAnalyVecForSort.end(), neiWaiPanBiLiuTongGu);
			//propertyVecRuBubbleSort(propertyAnalyVecForSort);
			vector<PROPERTY_t>::iterator proIter = propertyAnalyVecForSort.begin();
			int ziJinIndex = 1;
			while (proIter != propertyAnalyVecForSort.end())
			{
				proIter->zijinIdx = ziJinIndex++;
				++proIter;
			}
		}

		time_t timep;
		time(&timep);
		char tmp[64];
		strftime(tmp, sizeof(tmp), "%H%M%S", localtime(&timep));
		int localTime = atoi(tmp);
		struct myclass {//zhongXiaoDanJinBiLiuTong jingLiuRuBiLiuTong
			bool operator() (const PROPERTY_t& a, const PROPERTY_t& b) { return (a.zhuLiJingLiang < b.zhuLiJingLiang); }
			//bool operator() (const PROPERTY_t &a, const PROPERTY_t &b) { return (a.jingLiuRuBiLiuTong < b.jingLiuRuBiLiuTong); }
			//bool operator() (const PROPERTY_t &a, const PROPERTY_t &b) { return (a.chengJiaoBiLiuTong > b.chengJiaoBiLiuTong); }
			//bool operator() (const PROPERTY_t &a, const PROPERTY_t &b) { return (a.zhongXiaoDanJinBiLiuTong > b.zhongXiaoDanJinBiLiuTong); }
			//bool operator() (const PROPERTY_t &a, const PROPERTY_t &b) { return ((a.zhongDanJingEB + a.xiaoDanJingEB - a.zhuLiJingLiang) > (b.zhongDanJingEB + b.xiaoDanJingEB - b.zhuLiJingLiang)); }
			//bool operator() (const PROPERTY_t &a, const PROPERTY_t &b) { return ((a.zhongDanJingEB + a.xiaoDanJingEB  - a.zhuLiJingE / a.ziYouLiuTongShiZhi) > (b.zhongDanJingEB + b.xiaoDanJingEB- b.zhuLiJingE / b.ziYouLiuTongShiZhi)); }
		} cmpMethod;

		struct jingJia {
			bool operator() (const PROPERTY_t& a, const PROPERTY_t& b) { return (a.jingJiaLiangBi > b.jingJiaLiangBi); }
		} cmpMethodJingJia;

		vector<PROPERTY_t>& propertyAnalyVecSort = propertyV[vecIndex];
		//if ((localTime < 92500) && (localTime > 91500)) //  befor time 9:25
		if (0 == fileIndex)
		{
			std::sort(propertyAnalyVecSort.begin(), propertyAnalyVecSort.end(), cmpMethodJingJia);
		}
		else
		{
			//std::sort(propertyAnalyVecSort.begin(), propertyAnalyVecSort.end(), cmpMethod);
		}

		// sort all item
		/*limitUpReason_t limitupInfo;
		if (1 == fileIndex)
		{
			limitupInfo.limitShareOrdering(propertyAnalyVecSort);
		}*/

		chooseAnalyzeProperty(propertyAnalyVecSort, analyseVec, propertyAnalyVec);
		//std::sort(propertyAnalyVecSort.begin(), propertyAnalyVecSort.end(), compZiJinFuseDaDanJingE);

		//按涨停时间排序
		/*struct ztTime{
			bool operator() (const PROPERTY_t &a, const PROPERTY_t &b) { return (atoi(a.firstLimitTime) < atoi(b.firstLimitTime)); }
		} cmpZtTime;
		std::sort(propertyAnalyVec.begin(), propertyAnalyVec.end(), cmpZtTime);*/

		if (1 == fileIndex)
		{
			excelReadWrite.createExcelSheet(dateNow);
		}

		vector<string> newShareCodeVec;
		PROPERTY_t programBuyProty;
		int programFindFlag = 0;
		FILE* buyFp;
		buyFp = fopen(buyFileName, "at+");
		if (NULL == buyFp)
		{
			printf("Open buy file failed!\n");
			return;
		}
		int analyNum = propertyAnalyVec.size();
		//if (1 >= fileIndex)
		{
			// sort all item
			limitUpReason_t limitupInfo;
			if (1 == fileIndex)
			{
				//limitupInfo.limitShareOrdering(propertyAnalyVec);

				//程序下单
				//autoShareBuy(buyFp, propertyAnalyVec, programBuyProty, programFindFlag);
			}

			//提取涨停原因
			fprintf(rstFp, "涨停种类------------------------------------------------------------------------------------------------------------------------\n");
			vector<limitUpReason_t> ztrVec;
			ztrVec.clear();
			ztrVec.reserve(analyNum);
			limitupInfo.getLimitUpReason(propertyAnalyVec, ztrVec, newShareCodeVec);

			//加入持仓股
			resultSetBlock.clear();
			int analySize = independentAnalyVec.size();
			for (int analyIdx = 0; analyIdx < analySize; analyIdx++)
			{
				string indCode = independentAnalyVec[analyIdx].code;
				resultSetBlock.push_back(indCode);
			}
			//排序并打印结果
			propertyAnalyVecBlock.clear();
			limitupInfo.limitShareSort(rstFp, excelReadWrite, ztrVec, resultSetBlock, fileIndex, propertyAnalyVecBlock, proBanKuaiFirstVec, flag_guXinZhengShu);
			//提取创业板code
			for (int analyIdx = 0; analyIdx < resultSetBlock.size(); analyIdx++)
			{
				string indCode = resultSetBlock[analyIdx];
				if (!strncmp("SZ30", indCode.c_str(), 4))
				{
					chuangyebanSetBlock.push_back(indCode);
				}
			}

			// 用于去重
			int vectorSize = propertyAnalyVecBlock.size();
			vector<PROPERTY_t> propertyAnalyVecBlockDupRemove;
			propertyAnalyVecBlockDupRemove.reserve(vectorSize);
			propertyAnalyVecBlockDupRemove.clear();

			PROPERTY_t analyProtyExist = propertyAnalyVecBlock[0];
			propertyAnalyVecBlockDupRemove.push_back(analyProtyExist);
			for (int analyIdx = 1; analyIdx < vectorSize; analyIdx++)
			{
				PROPERTY_t analyProty = propertyAnalyVecBlock[analyIdx];
				if (strcmp(analyProty.code, analyProtyExist.code))
				{
					propertyAnalyVecBlockDupRemove.push_back(analyProty);
				}
				analyProtyExist = analyProty;
			}

			// 提取昨日涨停,今日竞价符合预期股票
			for (int analyIdx = 0; analyIdx < propertyAnalyVecBlockDupRemove.size(); analyIdx++)
			{
				PROPERTY_t analyProty = propertyAnalyVecBlockDupRemove[analyIdx];
				bool jinRiYiZiBanFlag = yiZiBanJudge(analyProty);
				bool bigDeal_and_Diandan = (analyProty.dianDanJinE > dianDanBigThreshold) && (jingJiaJinEThreshould < analyProty.zongJinE) && (analyProty.weiBi < weiBiMaxThresholdBigDeal);
				bool erban8_2to3 = (analyProty.continueDay == 2) && ((analyProty.zuoRiKaiPanZhangFu < 8.99) && (analyProty.zuoRiKaiPanZhangFu > 7.99)) && (!jinRiYiZiBanFlag);
				string indCode = analyProty.code;

				if (std::strstr(analyProty.suoShuHangYe, "服装") != nullptr)
				{
					std::cout << "Found 服装, " << analyProty.name << std::endl;
					if ((analyProty.dianDanJinE < 2400.0) && (analyProty.zhangFu < 9.0)) // 龙头股份20231218
					{
						continue;
					}
				}				

				// N字板判断，三天前涨停
				bool zhangTing3PreFlag = false;
				zhangTing_t zhangTing3Pre;
				// 前交易日一字板判断
				for (int zt3PreIdx = 0; zt3PreIdx < zhangTingVec3Pre.size(); zt3PreIdx++)
				{
					string zt3Code = zhangTingVec3Pre[zt3PreIdx].code;
					string::size_type index;
					index = indCode.find(zt3Code);
					if (index != string::npos)
					{
						zhangTing3PreFlag = true;
						zhangTing3Pre = zhangTingVec3Pre[zt3PreIdx];
						break;
					}
				}

				bool zuoRiyiZiBanTFlag = zuoRiYiZiBanTbanJudge(analyProty);
				bool zuoRiyiZiBan_Flag = zuoRiYiZiBanJudge(analyProty);

				bool fanBao_baoLiang_flag = (analyProty.zongJinE / analyProty.ziYouLiuTongShiZhi > 0.036) && (analyProty.zongJinE > 30000 * TENTHOUSAND); // 中粮资本，航天科技，平潭发展
				bool fanBao_notYiZi_flag = (zhangTing3PreFlag && (analyProty.continueDay == 1) && (!jinRiYiZiBanFlag));
				if ((fanBao_notYiZi_flag && (!bigDeal_and_Diandan))
					//&& (analyProty.zongJinE < 80000.0 * TENTHOUSAND)
					|| ((fanBao_notYiZi_flag && fanBao_baoLiang_flag))
					|| ((fanBao_notYiZi_flag && (analyProty.zuoRiKaiPanZhangFu > 9.99)))
					) // 反包N型板
				{
					// 2pre 收涨
					//if (zhangTing3Pre.maxPrice * 1.1 > analyProty.zuoRiZuiGao)
					if ((analyProty.pre2XianJia < analyProty.pre2KaiPan) || (zuoRiyiZiBanTFlag) || (analyProty.pre2ZhangFu < 0.01) || (analyProty.zuoRiKaiPanZhangFu < -4.0) || (zhangTing3Pre.continueDay >= 6))
					{
						continue;
					}
				}

				if ((analyProty.zongJinE > 100000 * TENTHOUSAND) && (analyProty.dianDanJinE < 30000.0)) // 海格通信，湖南黄金，天风证券
				{
					// 常山北明20261203
					if (zuoRiyiZiBan_Flag && (analyProty.zuoRiZongJinE < (80000.0 * TENTHOUSAND)) && (analyProty.zhangTingBan > 600.0) && (analyProty.continueDay > 4))
					{
						std::cout << "今日一字板，成交大于10亿，昨日一字板，" << analyProty.name << std::endl;
						fprintf(rstFp, "今日一字板，成交大于10亿，昨日一字板，%s\n", analyProty.name);
					}
					else 
					{
						continue;
					}
				}				

				/*if (analyProty.continueDay >= 3)
				{
					// 前交易日涨停判断
					bool zhangTingYiZiPreFlag = false;
					for (int ztPreIdx = 0; ztPreIdx < zhangTingVecPre.size(); ztPreIdx++)
					{
						string ztCode = zhangTingVecPre[ztPreIdx].code;
						string::size_type index;
						index = indCode.find(ztCode);
						if (index != string::npos)
						{
							zhangTingYiZiPreFlag = zhangTingYiZiBanJudge(zhangTingVecPre[ztPreIdx]);
							break;
						}
					}
					bool zhangTingYiZi2PreFlag = false;
					for (int ztPreIdx = 0; ztPreIdx < zhangTingVec2Pre.size(); ztPreIdx++)
					{
						string zt2Code = zhangTingVec2Pre[ztPreIdx].code;
						string::size_type index;
						index = indCode.find(zt2Code);
						if (index != string::npos)
						{
							zhangTingYiZi2PreFlag = zhangTingYiZiBanJudge(zhangTingVec2Pre[ztPreIdx]);
							break;
						}
					}
					bool zhangTingYiZi3PreFlag = false;
					for (int ztPreIdx = 0; ztPreIdx < zhangTingVec3Pre.size(); ztPreIdx++)
					{
						string zt3Code = zhangTingVec3Pre[ztPreIdx].code;
						string::size_type index;
						index = indCode.find(zt3Code);
						if (index != string::npos)
						{
							zhangTingYiZi3PreFlag = zhangTingYiZiBanJudge(zhangTingVec3Pre[ztPreIdx]);
							break;
						}
					}
					if (zhangTingYiZiPreFlag && zhangTingYiZi2PreFlag && zhangTingYiZi3PreFlag)
					{
						continue;
					}
				}*/

				bool dianDanBig_chengJiaoBig_flag = (jingJiaJinEThreshould < analyProty.zongJinE) && (analyProty.dianDanJinE > dianDanBigThreshold);

				if (analyProty.continueDay >= 2)
				{
					// 前交易日涨停判断
					bool zhangTingPreFlag = false;
					bool zhangTingYiZiPreFlag = false;
					bool zhangTingYiZiTPreFlag = false;
					float kaiPanZhangFu_pre = 0.0;
					float zhenFu_pre = 0.0;
					float zhenFu_pre2 = 0.0;
					for (int ztPreIdx = 0; ztPreIdx < zhangTingVecPre.size(); ztPreIdx++)
					{
						string ztCode = zhangTingVecPre[ztPreIdx].code;						
						string::size_type index;
						index = indCode.find(ztCode);
						if (index != string::npos)
						{
							zhangTing_t zhangTingPre = zhangTingVecPre[ztPreIdx];
							zhangTingPreFlag = true;
							zhangTingYiZiPreFlag = zhangTingYiZiBanJudge(zhangTingPre);
							zhangTingYiZiTPreFlag = zhangTingYiZiBanTbanJudge(zhangTingPre);

							float shouPanPrice_pre = zhangTingPre.endPrice / 1.1;
							kaiPanZhangFu_pre = (zhangTingPre.startPrice - shouPanPrice_pre) / shouPanPrice_pre * 100.0;
							zhenFu_pre = zhangTingPre.zhenFu;
							break;
						}
					}
					bool zhangTing2PreFlag = false;
					bool zhangTingYiZi2PreFlag = false;
					bool zhangTingYiZiT2PreFlag = false;
					for (int ztPreIdx = 0; ztPreIdx < zhangTingVec2Pre.size(); ztPreIdx++)
					{
						string zt2Code = zhangTingVec2Pre[ztPreIdx].code;
						string::size_type index;
						index = indCode.find(zt2Code);
						if (index != string::npos)
						{
							zhangTing2PreFlag = true;
							zhangTingYiZi2PreFlag = zhangTingYiZiBanJudge(zhangTingVec2Pre[ztPreIdx]);
							zhangTingYiZiT2PreFlag = zhangTingYiZiBanTbanJudge(zhangTingVec2Pre[ztPreIdx]);

							zhenFu_pre2 = zhangTingVec2Pre[ztPreIdx].zhenFu;
							break;
						}
					}
					bool zhangTing3PreFlag = false;
					bool zhangTingYiZi3PreFlag = false;
					bool zhangTingYiZiT3PreFlag = false;
					for (int ztPreIdx = 0; ztPreIdx < zhangTingVec3Pre.size(); ztPreIdx++)
					{
						string zt3Code = zhangTingVec3Pre[ztPreIdx].code;
						string::size_type index;
						index = indCode.find(zt3Code);
						if (index != string::npos)
						{
							zhangTing3PreFlag = true;
							zhangTingYiZi3PreFlag = zhangTingYiZiBanJudge(zhangTingVec3Pre[ztPreIdx]);
							zhangTingYiZiT3PreFlag = zhangTingYiZiBanTbanJudge(zhangTingVec2Pre[ztPreIdx]);
							break;
						}
					}
					bool zhangTing4PreFlag = false;
					bool zhangTingYiZi4PreFlag = false;
					int zhangTingYiZi4Pre_continueDay = 0;
					for (int ztPreIdx = 0; ztPreIdx < zhangTingVec4Pre.size(); ztPreIdx++)
					{
						string zt3Code = zhangTingVec4Pre[ztPreIdx].code;
						string::size_type index;
						index = indCode.find(zt3Code);
						if (index != string::npos)
						{
							zhangTing4PreFlag = true;
							zhangTingYiZi4PreFlag = zhangTingYiZiBanJudge(zhangTingVec4Pre[ztPreIdx]);
							zhangTingYiZi4Pre_continueDay = zhangTingVec4Pre[ztPreIdx].continueDay;
							break;
						}
					}
					//if (zhangTingYiZiPreFlag && zhangTingYiZi2PreFlag && ((analyProty.dianDanJinE < 1900.0) || (analyProty.zhangFu < 9.0)))
					//if (zhangTingYiZiPreFlag && zhangTingYiZi2PreFlag && ((analyProty.dianDanJinE < 5900.0) && (analyProty.zhangFu < 5.0)))
					if (zhangTingYiZiPreFlag && zhangTingYiZi2PreFlag && (analyProty.continueDay == 2) && (analyProty.zhangFu < 5.0) && (analyProty.dianDanJinE < 5900.0))
					{
						continue; // 昆药集团
					}
					if (zhangTingYiZiPreFlag && zhangTingYiZi2PreFlag && (!jinRiYiZiBanFlag) && (analyProty.continueDay == 2) && (28000.0 * TENTHOUSAND < analyProty.zongJinE) && (analyProty.dianDanJinE < 5900.0))
					{
						std::cout << "连续两个一字, 今日非一字成交大于2.8亿，" << analyProty.name << std::endl;
						fprintf(rstFp, "连续两个一字， 今日非一字成交大于2.8亿，%s\n", analyProty.name);
						continue; // 东风股份20241113
					}
					// 华东重机20261119
					if (zhangTingYiZiPreFlag && zhangTingYiZi2PreFlag && (!zhangTingYiZi3PreFlag) && (analyProty.continueDay > 3) && (analyProty.continueDay < 6) && (40000.0 * TENTHOUSAND < analyProty.zongJinE) && (analyProty.zongJinE / analyProty.ziYouLiuTongShiZhi > 0.05) && (analyProty.zhangTingBan < 300.0))
					{
						std::cout << "连续两个一字, 大成交4亿， 四五板， " << analyProty.name << std::endl;
						fprintf(rstFp, "连续两个一字，大成交4亿， 四五板， %s\n", analyProty.name);
						continue;
					}
					// 鑫科材料20220720 dianDanJinE < 4000.0 江南化工20250723
					if ((!zhangTingYiZiPreFlag) && zhangTingYiZiTPreFlag && (!zhangTingYiZi2PreFlag) && zhangTingYiZiT2PreFlag && (analyProty.continueDay == 2) && (analyProty.dianDanJinE < dianDanBigThreshold))
					{
						std::cout << "连续两个T字, 垫单较小， " << analyProty.name << std::endl;
						fprintf(rstFp, "连续两个T字, 垫单较小， %s\n", analyProty.name);
						continue;
					}
					// 永杉锂业20260507 大业股份20261022
					if (zhangTingYiZiPreFlag && zhangTingYiZi2PreFlag && (!zhangTingYiZi3PreFlag)&& (!jinRiYiZiBanFlag) && (analyProty.continueDay > 3) && (analyProty.continueDay < 6) && (analyProty.dianDanJinE < dianDanBigThreshold))
					{
						std::cout << "四五板连续两个一字,垫单小于7000，" << analyProty.name << std::endl;
						fprintf(rstFp, "四五板连续两个一字，垫单小于7000， %s\n", analyProty.name);
						continue;
					}
					if (zhangTingYiZiPreFlag && zhangTingYiZi2PreFlag && (jinRiYiZiBanFlag) && (analyProty.continueDay == 2) && (60000.0 * TENTHOUSAND < analyProty.zongJinE) && (analyProty.zhangTingBan < 240.0))
					{
						std::cout << "连续两个一字，今日一字，大成交6亿, " << analyProty.name << std::endl;
						fprintf(rstFp, "连续两个一字，今日一字，大成交6亿， %s\n", analyProty.name);
						continue; // 东华软件20241113
					}
					if (zhangTingYiZiPreFlag && zhangTingYiZi2PreFlag && (jinRiYiZiBanFlag) && (analyProty.continueDay == 2) && (analyProty.zhangTingBan < 200.0) && (analyProty.dianDanJinE < dianDanBigThreshold) && (std::strstr(analyProty.limitReason, "重组") == nullptr))
					{
						std::cout << "连续两个一字，重组股, " << analyProty.name << std::endl;
						fprintf(rstFp, "连续两个一字，重组股， %s\n", analyProty.name);
						continue; //中化装备20250731 金科股份20260706
					}
					if (zhangTingYiZiPreFlag && zhangTingYiZi2PreFlag && zhangTingYiZi3PreFlag && (jinRiYiZiBanFlag) && (analyProty.continueDay == 3) && (analyProty.zhangTingBan < 200.0) && (analyProty.dianDanJinE < dianDanBigThreshold) && (std::strstr(analyProty.limitReason, "重组") == nullptr))
					{
						std::cout << "连续三个一字，重组股, " << analyProty.name << std::endl;
						fprintf(rstFp, "连续三个一字，重组股， %s\n", analyProty.name);
						continue; //云维股份20241226
					}
					if (zhangTingYiZiPreFlag && zhangTingYiZi2PreFlag && zhangTingYiZi3PreFlag && (analyProty.continueDay == 3) && (dianDanBigThreshold > analyProty.dianDanJinE) && (std::strstr(analyProty.limitReason, "业绩") == nullptr))
					{
						// 克来机电20261126  (analyProty.continueDay <= 5) 华脉科技20230303
						std::cout << "连续三个一字，垫单小, " << analyProty.name << std::endl;
						fprintf(rstFp, "连续三个一字，垫单小， %s\n", analyProty.name);
						continue;
					}
					if (zhangTingYiZiPreFlag && zhangTingYiZi2PreFlag && zhangTingYiZi3PreFlag && (analyProty.continueDay == 4) && (analyProty.zongJinE / analyProty.ziYouLiuTongShiZhi > 0.09) && (std::strstr(analyProty.limitReason, "业绩") == nullptr))
					{
						// 华脉科技20230303
						std::cout << "四板连续三个一字，垫单小, " << analyProty.name << std::endl;
						fprintf(rstFp, "四板连续三个一字，垫单小， %s\n", analyProty.name);
						continue;
					}
					if (zhangTingYiZiPreFlag && zhangTingYiZi2PreFlag && (analyProty.continueDay >= 3) && 
						((analyProty.dianDanJinE < 1800.0) || (analyProty.weiBi < -72.0) || (analyProty.zhangFu < 5.0)))
					{
						continue; // 启明信息，华银电力20250409
					}
					if (zhangTingYiZiPreFlag && zhangTingYiZi2PreFlag && zhangTingYiZi3PreFlag && (analyProty.continueDay >= 3) && 
						((analyProty.dianDanJinE < 1800.0) || (analyProty.weiBi < -61.0) || (analyProty.zhangFu < 5.0)))
					{
						continue; // 东贝集团 东方精工
					}

					if (zhangTingYiZiPreFlag && zhangTingYiZi2PreFlag && (analyProty.continueDay >= 2) && (analyProty.zhangTingBan < 240.0) &&
						((analyProty.dianDanJinE < dianDanBigThreshold) && (analyProty.zongJinE / analyProty.ziYouLiuTongShiZhi > 0.06)) && (analyProty.zongJinE > 35000.0 * TENTHOUSAND)
						)
					{
						continue; // 阳光照明20261103 永悦科技20240320
					}

					if (zhangTingYiZiPreFlag && zhangTingYiZi2PreFlag && zhangTingYiZi3PreFlag && (analyProty.continueDay >= 3) &&
						((29099.0 * TENTHOUSAND < analyProty.zongJinE) && (analyProty.dianDanJinE < 5000.0) && (!jinRiYiZiBanFlag))
						)
					{
						std::cout << "连续三个一字，成交大于2.9亿，今日非一字, " << analyProty.name << std::endl;
						fprintf(rstFp, "连续三个一字，成交大于2.9亿，今日非一字, %s\n", analyProty.name);
						continue; // 高乐股份 三峡新材 博云新材
					}
					//if ((analyProty.zuoRiKaiPanZhangFu > 8.9) && zhangTingYiZi2PreFlag && jinRiYiZiBanFlag && (analyProty.continueDay >= 3) && (analyProty.dianDanJinE < 5900.0) && (analyProty.zhangTingBan < 50.0))
					{
						//continue; // 新赛股份
					}
					// 安徽建工 绿发电力 圣龙股份20231122
					if ((analyProty.zuoRiKaiPanZhangFu > 6.0) && (analyProty.pre2KaiPan > (analyProty.pre2XianJia / (1.1*0.94))) && (!zhangTingYiZiTPreFlag) && (!zhangTingYiZiT2PreFlag) && (analyProty.guXingPingFen < 48.0))
					{
						continue; //  && (analyProty.dianDanJinE < 3000.0)
					}

					// 皖通科技20231129 绿发电力
					if ((analyProty.zuoRiKaiPanZhangFu > 6.0) && (analyProty.pre2KaiPan > (analyProty.pre2XianJia / (1.1 * 0.94))) && 
						(!zhangTingYiZiTPreFlag) && (!zhangTingYiZiT2PreFlag) && (zhangTingYiZi3PreFlag) && (analyProty.dianDanJinE < dianDanBigThreshold))
					{
						continue;
					}

					// 大豪科技20230830 dianDanJinE < 3000.0 儒意电影20260717
					if ((analyProty.zuoRiKaiPanZhangFu > 5.0) && (analyProty.pre2KaiPan > (analyProty.pre2XianJia / (1.1 * 0.955))) && (analyProty.continueDay == 2) &&
						(!zhangTingYiZiTPreFlag) && (!zhangTingYiZiT2PreFlag) && (analyProty.dianDanJinE < 5000.0))
					{
						std::cout << "二板连续两个高开, " << analyProty.name << std::endl;
						fprintf(rstFp, "二板连续两个高开， %s\n", analyProty.name);
						continue;
					}

					// 福龙马20241227
					if (zuoRiyiZiBan_Flag && (analyProty.pre2KaiPan > (analyProty.pre2XianJia / 1.1 * 1.09)) && (!zhangTingYiZiT2PreFlag) && (analyProty.continueDay == 3) &&
						(analyProty.pre3KaiPan > (analyProty.pre3XianJia / 1.1 * 1.05)) && (!zhangTingYiZiT3PreFlag) &&
						(!jinRiYiZiBanFlag) && (analyProty.dianDanJinE < dianDanBigThreshold)
						)
					{
						std::cout << "三板连续高开, " << analyProty.name << std::endl;
						fprintf(rstFp, "三板连续高开， %s\n", analyProty.name);
						continue;
					}

					// 远东传动20250321 青山纸业20250911
					if ((analyProty.zuoRiKaiPanZhangFu > 5.5) && (!zhangTingYiZiTPreFlag) && (jinRiYiZiBanFlag) && (analyProty.continueDay == 2) &&
						(28000.0 * TENTHOUSAND < analyProty.zongJinE) && (analyProty.zhangTingBan < 200.0) && (analyProty.preJingJiaZongJinE > jingJiaJinEThreshould)
						)
					{
						std::cout << "二板高开一字放量, " << analyProty.name << std::endl;
						fprintf(rstFp, "二板高开一字放量， %s\n", analyProty.name);
						continue;
					}

					// 通达股份20250519
					if ((analyProty.zuoRiKaiPanZhangFu > 7.0) && (!zhangTingYiZiTPreFlag) && (jinRiYiZiBanFlag) && (analyProty.continueDay == 2) && (analyProty.dianDanJinE < dianDanBigThreshold) &&
						(jingJiaJinEThreshould > analyProty.zongJinE) && (7000.0 * TENTHOUSAND < analyProty.zongJinE) && (analyProty.zhangTingBan < 280.0) && (analyProty.preJingJiaZongJinE > jingJiaJinEThreshould)
						)
					{
						std::cout << "二进三，昨日开盘涨幅大于7，且小于9，今日一字， %s\n" << analyProty.name << std::endl;
						fprintf(rstFp, "二进三，昨日开盘涨幅大于7，且小于9，今日一字， %s\n", analyProty.name);
						continue;
					}

					// 达华智能20250321 山子高科20241107
					/*if ((analyProty.zuoRiKaiPanZhangFu > 5.0) && (!zhangTingYiZiTPreFlag) && (jinRiYiZiBanFlag) && (analyProty.continueDay == 2) &&
						(jingJiaJinEThreshould < analyProty.zongJinE) && (analyProty.zhangTingBan < 45.0) && (analyProty.preJingJiaZongJinE > jingJiaJinEThreshould)
						)
					{
						std::cout << "二板高开一字小封单, " << analyProty.name << std::endl;
						fprintf(rstFp, "二板高开一字小封单， %s\n", analyProty.name);
						continue;
					}*/

					// 广百股份20261117
					if ((analyProty.zuoRiKaiPanZhangFu > 9.0) && (analyProty.zhangFu > 9.0) && (analyProty.continueDay > 2) &&
						(!zhangTingYiZiTPreFlag) && (!zhangTingYiZi2PreFlag) && (analyProty.dianDanJinE < 3500.0))
					{
						std::cout << "三板连续两个高开,昨日竞价大于9, 今日竞价大于9, %s\n" << analyProty.name << std::endl;
						fprintf(rstFp, "三板连续两个高开， %s\n", analyProty.name);
						continue;
					}

					// 泰尔股份20241011
					if (zhangTingYiZiPreFlag && jinRiYiZiBanFlag && (analyProty.continueDay == 2) &&
						(analyProty.dianDanJinE < 1000.0)) // yiZiBanDianDanBigThreshold
					{
						std::cout << "二板，昨日一字，今日一字, " << analyProty.name << std::endl;
						fprintf(rstFp, "二板，昨日一字，今日一字， %s\n", analyProty.name);
						continue;
					}

					// 税友股份20240703
					if (zhangTing4PreFlag && (zhangTingYiZi4Pre_continueDay >= 2) && (!zhangTing3PreFlag) && (analyProty.continueDay >= 2) &&
						zhangTingYiZiPreFlag && (analyProty.limitUpMoney < 17000.0 * TENTHOUSAND) && //&& (analyProty.preJingJiaZongJinE > jingJiaJinEThreshould)
						(analyProty.zongJinE > jingJiaJinEThreshould) && jinRiYiZiBanFlag && (analyProty.zhangTingBan < 240.0))
					{
						std::cout << "二板，昨日一字竞价放量封单一般，今日一字继续放量, 且封单较小" << analyProty.name << std::endl;
						fprintf(rstFp, "二板，昨日一字竞价放量封单一般，今日一字继续放量, 且封单较小， %s\n", analyProty.name);
						continue;
					}

					// 协鑫能科  && zhenFu_pre < 4.0  巨轮智能20241205
					if ((kaiPanZhangFu_pre > 8.0 && (!zhangTingYiZiPreFlag)) && zhangTingYiZi2PreFlag && (analyProty.continueDay >= 4) && 
						(!jinRiYiZiBanFlag) && (analyProty.zhangFu > 8.0) && (20000.0 * TENTHOUSAND < analyProty.zongJinE) && (analyProty.dianDanJinE < 13000.0))
					{
						continue;
					}

					// 天洋新材20260605  西安饮食20221216
					if ((!zhangTingYiZiPreFlag) && zhangTingYiZi2PreFlag && (analyProty.continueDay >= 3) &&
						(!jinRiYiZiBanFlag) && (analyProty.zhangFu > 6.0) && (analyProty.dianDanJinE < 3800.0))
					{
						continue;
					}

					// 基蛋生物20260319 众泰汽车
					if ((!zhangTingYiZiTPreFlag) && (!zhangTingYiZi2PreFlag) && (analyProty.continueDay == 2) && (analyProty.zuoRiZongJinE < (50000.0 * TENTHOUSAND)) &&
						(analyProty.zhangFu < 9.0) && (analyProty.zhangFu > 6.0) && (analyProty.dianDanJinE < 3500.0)// && (analyProty.guXingPingFen < 35.0) // && (analyProty.dianDanJinE < 4700.0)
						)
					{
						continue;
					}

					// 惠程科技20230217
					if ((!zhangTingYiZiPreFlag) && (!zhangTingYiZi2PreFlag) && (analyProty.continueDay == 2) &&
						(analyProty.zhangFu < 9.0) && (analyProty.zhangFu > 6.0) && (analyProty.dianDanJinE < 2000.0) && (5.0 < analyProty.zongJinE / analyProty.limitUpMoney) && (2000.0 * TENTHOUSAND > analyProty.limitUpMoney))
					{
						continue;
					}

					// 百花医药20260806
					if ((kaiPanZhangFu_pre > 8.0 && (!zhangTingYiZiPreFlag)) && zhangTingYiZi2PreFlag && (analyProty.continueDay == 2) &&
						(!jinRiYiZiBanFlag) && (analyProty.zhangFu > 6.0) && 
						((analyProty.dianDanJinE < 3000.0) || ((analyProty.zongLiuRuBiLiuTong < 0.01) && (analyProty.dianDanJinE < dianDanBigThreshold)))
						//((analyProty.dianDanJinE < 4200.0) || ((analyProty.dianDanJinE < 3000.0) && (analyProty.zongLiuRuBiLiuTong < 0.008)))
						)
					{
						continue; // 风语筑20260211 上海石化20260605  4200.0
					}

					// 杭电股份20260204  恒润股份20231026 博瑞传播20220105
					// 涨停后T板，封单小于2亿
					if (zhangTingYiZiTPreFlag && zhangTingYiZi2PreFlag && (analyProty.continueDay >= 2) && (20000.0 * TENTHOUSAND > analyProty.limitUpMoney) &&
						(!jinRiYiZiBanFlag) && (analyProty.zhangFu > 6.0) && (analyProty.dianDanJinE < 2500.0))
					{
						continue;
					}

					// 畅联股份 20240130
					if ((kaiPanZhangFu_pre > 9.0 && (!zhangTingYiZiPreFlag)) && zhangTingYiZi2PreFlag && zhangTingYiZi3PreFlag && (analyProty.continueDay >= 4) &&
						(!jinRiYiZiBanFlag) && (analyProty.zhangFu > 8.0) && (4000.0 * TENTHOUSAND > analyProty.limitUpMoney))
					{
						continue;
					}

					// 北部湾港20220413
					if ((zhenFu_pre > 14.0 && (zhenFu_pre2 > 14.0)) && (analyProty.continueDay >= 4) &&
						(!jinRiYiZiBanFlag) && (analyProty.zhangFu > 8.0) && (analyProty.dianDanJinE < 4700.0))
					{
						continue;
					}

					// 南天信息20240923  星网锐捷20260707
					if (zhangTing4PreFlag && (zhangTingYiZi4Pre_continueDay >= 2) && (!zhangTing3PreFlag) && (analyProty.continueDay >= 2) &&
						(!jinRiYiZiBanFlag) && (analyProty.zhangFu < 9.0) && (!dianDanBig_chengJiaoBig_flag))
					{
						continue;
					}

					// 粤传媒20241219
					if (zhangTing4PreFlag && (zhangTingYiZi4Pre_continueDay >= 2) && (!zhangTing3PreFlag) && (analyProty.continueDay >= 2) &&
						 (!dianDanBig_chengJiaoBig_flag))
					{
						continue;
					}

					// 瑞斯康达20241219
					//bool dianDanBig_chengJiaoBig_flag = (jingJiaJinEThreshould < analyProty.zongJinE) && (analyProty.dianDanJinE > dianDanBigThreshold);
					if (zhangTing4PreFlag && (zhangTingYiZi4Pre_continueDay >= 1) && (!zhangTing3PreFlag) && (analyProty.continueDay >= 2) &&
						((!jinRiYiZiBanFlag) || (analyProty.dianDanJinE < 4000.0))
						)
					{
						// 金开新能20260310 
						if (zhangTingYiZiPreFlag && (analyProty.zuoRiZongJinE < (30000.0 * TENTHOUSAND)) && (analyProty.dianDanJinE > 4000.0))
						{
							std::cout << "反包二板，昨日一字 " << analyProty.name << std::endl;
							fprintf(rstFp, "反包二板，昨日一字， %s\n", analyProty.name);
						}
						else
						{
							std::cout << "反包二板， " << analyProty.name << std::endl;
							fprintf(rstFp, "反包二板， %s\n", analyProty.name);
							continue;
						}
					}

					// 潞化科技20260316  三佳科技20260527  山河智能20250724
					if (zhangTingYiZiTPreFlag && (analyProty.zuoRiKaiPanZhangTing < 970.0 * TENTHOUSAND) && (analyProty.continueDay < 4) &&
						(!jinRiYiZiBanFlag) && (analyProty.zhangFu < 8.8) && (analyProty.zhangFu > 7.0) && (analyProty.dianDanJinE < 2600.0))
					{
						continue; //杭电股份20260204 2640  贝肯能源20220907 zhangFu < 9.0)  天地在线
					}

					// 积成电子20240515
					if (zhangTingYiZiTPreFlag && (analyProty.zuoRiKaiPanZhangTing < 10.0 * TENTHOUSAND) && (analyProty.continueDay > 3) &&
						(!jinRiYiZiBanFlag) && (analyProty.zhangFu < 8.8) && (analyProty.zhangFu > 7.0) && (analyProty.dianDanJinE < 3600.0))
					{
						continue;
					}

					// 积成电子20240515  摩恩电气20251111 东方时尚20240322
					//if ((!zhangTingYiZiPreFlag) && (analyProty.continueDay > 3) && (analyProty.zhangFu < 8.0) && (analyProty.zhangFu > 7.0) && (!dianDanBig_chengJiaoBig_flag) && (analyProty.zongLiuRuBiLiuTong < 0.003) && (analyProty.weiBi < -30.0))
					if ((!zhangTingYiZiPreFlag) && (analyProty.continueDay > 3) && (analyProty.zhangFu < 8.0) && (analyProty.zhangFu > 7.0) && 
						((jingJiaJinEThreshould > analyProty.zongJinE) || (analyProty.dianDanJinE < 3000.0) || (analyProty.weiBi < -30.0))
						)
					{
						std::cout << "四板，开盘涨幅低于8，且大于7" << analyProty.name << std::endl;
						fprintf(rstFp, "四板，开盘涨幅低于8，且大于7， %s\n", analyProty.name);
						continue;
					}

					//property.zuoRiKaiPanZhangTing
				}

				// bool dianDanBig_chengJiaoBig_flag = (jingJiaJinEThreshould < analyProty.zongJinE) && (analyProty.dianDanJinE > dianDanBigThreshold);
				
				//昨日非一字或T字的首板，成交需大于2亿
				if (
					(!zuoRiyiZiBanTFlag) && (cnt_int > 20220101) && (analyProty.zuoRiZongJinE < (23000.0 * TENTHOUSAND)) && (analyProty.dianDanJinE < 2000.0) && (analyProty.weiBi < -30.0) && (analyProty.continueDay == 1) && (analyProty.zhangTingBan < 90.0)
					)
				{
					std::cout << "首板成交额低， " << analyProty.name << std::endl;
					fprintf(rstFp, "首板成交额低， %s\n", analyProty.name);
					//continue;
				}
				if (
					(!zuoRiyiZiBanTFlag) && (cnt_int > 20220101) && (analyProty.zuoRiZongJinE < (50000.0 * TENTHOUSAND)) && (analyProty.zuoRiZongJinE / analyProty.zongJinE < 5.5) && (analyProty.zhangTingBan < 85.0)
					&& (analyProty.dianDanJinE < 2000.0) && (analyProty.weiBi < -30.0) && (analyProty.continueDay > 1)
					)
				{
					// 众泰汽车20260910  光洋股份20231028
					std::cout << "二板及以上成交额低， " << analyProty.name << std::endl;
					fprintf(rstFp, "二板及以上成交额低， %s\n", analyProty.name);
					continue;
				}

				if (
					(!zuoRiyiZiBanTFlag) && (analyProty.zuoRiKaiPanZhangFu > 7.0) && jinRiYiZiBanFlag && (cnt_int > 20220101) && 
					(analyProty.zuoRiZongJinE < (50000.0 * TENTHOUSAND)) && (analyProty.zuoRiZongJinE / analyProty.zongJinE < 5.5) && (analyProty.zhangTingBan < 85.0)
					&& (analyProty.dianDanJinE < dianDanBigThreshold) && (analyProty.continueDay > 1)
					)
				{
					// 远达环保20241111 zhangTingBan < 140.0  美丽云20260722
					std::cout << "二板及以上一字板，昨日成交额低且高开， " << analyProty.name << std::endl;
					fprintf(rstFp, "二板及以上一字板，昨日成交额低且高开， %s\n", analyProty.name);
					continue;
				}

				if (
					(!zuoRiyiZiBanTFlag) && (cnt_int > 20220101) && (analyProty.zuoRiZongJinE < (50000.0 * TENTHOUSAND)) && (analyProty.zuoRiZongJinE / analyProty.zongJinE < 7.0) && (analyProty.zhangTingBan < 85.0)
					&& (analyProty.dianDanJinE < 3500.0) && (analyProty.continueDay > 3)
					)
				{
					// 双成药业20250418
					std::cout << "四板及以上成交额低， " << analyProty.name << std::endl;
					fprintf(rstFp, "四板及以上成交额低， %s\n", analyProty.name);
					continue;
				}
				
				// 首板昨日开盘小于-4
				if ((analyProty.zuoRiKaiPanZhangFu < -4.0) && (analyProty.continueDay == 1) &&
					(!jinRiYiZiBanFlag) && (!dianDanBig_chengJiaoBig_flag) && (analyProty.zhangFu < 8.0)
					)
				{
					std::cout << "首板昨日开盘小于-4， " << analyProty.name << std::endl;
					fprintf(rstFp, "首板昨日开盘小于-4， %s\n", analyProty.name);
					continue;
				}

				// 京粮控股20260902
				if ((analyProty.zongJinE > analyProty.dianDanJinE * 6.0 * TENTHOUSAND) && (analyProty.continueDay == 1) &&
					(!jinRiYiZiBanFlag) && (analyProty.dianDanJinE < 1800.0) && (analyProty.zhangFu > 9.0)
					)
				{
					std::cout << "首板成交是垫单的6倍以上， " << analyProty.name << std::endl;
					fprintf(rstFp, "首板成交是垫单的6倍以上， %s\n", analyProty.name);
					continue;
				}

				// 云鼎科技20261214
				if ((analyProty.zongJinE > analyProty.dianDanJinE * 6.0 * TENTHOUSAND) && (analyProty.continueDay == 1) && (analyProty.limitOpenCount > 3) &&
					(!jinRiYiZiBanFlag) && (analyProty.dianDanJinE < 2500.0) && (analyProty.zhangFu > 9.0)
					)
				{
					std::cout << "首板成交是垫单的6倍以上， " << analyProty.name << std::endl;
					fprintf(rstFp, "首板成交是垫单的6倍以上， %s\n", analyProty.name);
					continue;
				}
				// 可川科技20260513 锌业股份20260623
				if (zuoRiyiZiBan_Flag && (analyProty.zongJinE > jingJiaJinEThreshould) && (analyProty.continueDay == 1) && (analyProty.zuoRiZongJinE > (15000.0 * TENTHOUSAND)) &&
					(jinRiYiZiBanFlag) && (analyProty.dianDanJinE < 4500.0) && (analyProty.zhangTingBan < 120.0)
					)
				{
					std::cout << "首板一字成交大，今日一字封单小， " << analyProty.name << std::endl;
					fprintf(rstFp, "首板一字成交大，今日一字封单小， %s\n", analyProty.name);
					continue;
				}

				// 华纺股份20220425
				if (
					(analyProty.limitUpMoney < 5000.0 * TENTHOUSAND) && (1.6 < analyProty.zongJinE / analyProty.limitUpMoney) && (analyProty.limitOpenCount > 7) && (analyProty.zhangFu < 6.0) && (analyProty.dianDanJinE < 6000.0)
					)
				{
					continue; // 好上好20250630
				}

				// 经纬纺机20220406 明星电力20240513 大东南20250625
				if (
					(analyProty.limitUpMoney < 6000.0 * TENTHOUSAND) && (1.0 < analyProty.zongJinE / analyProty.limitUpMoney) && (analyProty.continueDay == 1) && (analyProty.guXingPingFen < 26.0) && (!jinRiYiZiBanFlag) && (analyProty.dianDanJinE < 1900.0)
					)
				{
					continue;
				}

				// 天洋新材20261112
				if (
					(analyProty.continueDay == 1) && (analyProty.zhangFu > 7.0) && (analyProty.zhangFu < 8.6) && (analyProty.dianDanJinE < 3900.0) && (analyProty.zongLiuRuBiLiuTong > 0.0045)
					)
				{
					std::cout << "首板抢竞价，开盘涨幅低于9，且垫单较小" << analyProty.name << std::endl;
					fprintf(rstFp, "首板抢竞价，开盘涨幅低于9，且垫单较小， %s\n", analyProty.name);
					continue;
				}

				// 三生国健
				bool jingJiaJinE_flag = ((danRiJingJiaThreshould * TENTHOUSAND) < analyProty.zongJinE) && (analyProty.zongJinE / analyProty.ziYouLiuTongShiZhi > danRiJingJiaRatio);
				bool zuoRiJinRi_yiZi_fangliang = zuoRiyiZiBan_Flag && jinRiYiZiBanFlag && (analyProty.continueDay > 1) && (zhangTingBanMaxThreshold * ONE_MILLION < analyProty.zongJinE) && ((analyProty.zhangTingBan < jinRiJingJiaLimitUpMoney));
				bool zuoRiJinRi_yiZi_fangliang_or_weibi = (!zuoRiJinRi_yiZi_fangliang) || (analyProty.dianDanJinE > 4500.0);
				bool dianDanBig_2YiziTo3_flag = (zuoRiyiZiBan_Flag && (analyProty.continueDay == 2) && (analyProty.dianDanJinE < dianDanBigThreshold_2YiziTo3));// 二进三，二板非一字或垫单大

				// 孚日股份 西陇科学
				bool erDayu5_sanXiaoyu9_2To3_flag = ((analyProty.continueDay == 2) &&
					((analyProty.zuoRiKaiPanZhangFu > 5.0) && (analyProty.zuoRiKaiPanZhangFu < 9.0)) &&
					(analyProty.zongLiuRuBiLiuTong < zongLiuRuThreshold1 + 0.0035) &&
					(analyProty.zhangFu < 9.0) && (analyProty.zhangFu > 7.0) && (jingJiaJinEThreshould > analyProty.zongJinE) && (analyProty.dianDanJinE < dianDanBigThreshold)
					);// 二进三，二板大于5，三板小于9，垫单和成交不达标, 
				bool notYizi_bigWeibi_flag = ((analyProty.zhangTingBan < zhangTingBanThreshold) || (analyProty.weiBi > weiBiMaxThresholdUpperLimit)) && (!jinRiYiZiBanFlag);
				bool zhangTingJia_bigWeibi = ((analyProty.zhangFu > kaiPanZfMaxLimit) && (analyProty.weiBi > weiBiMaxThreshold) && (analyProty.dianDanJinE > gaoWeiBidianDanThreshold + analyProty.continueDay * 100.0) && (analyProty.zongJinE < analyProty.dianDanJinE * TENTHOUSAND * 6.0));

				bool zuoRiYiZi_bigDeal_bigDianDan = zuoRiyiZiBan_Flag && (18000.0 * TENTHOUSAND < analyProty.zongJinE) && (analyProty.dianDanJinE > dianDanBigThreshold) && (analyProty.zhangFu > 4.5);

				bool zuoRiyiZiBanT_bigDeal_bigDianDan = zuoRiyiZiBanTFlag && (bigDeal_and_Diandan) && (analyProty.zhangFu > 5.0);
				//bool bigDeal_and_Diandan = (analyProty.dianDanJinE > dianDanBigThreshold) && (jingJiaJinEThreshould < analyProty.zongJinE) && (analyProty.weiBi < weiBiMaxThresholdBigDeal);
				bool zuoRiYiZi_fangLiang_bigLimit = 30000.0 * TENTHOUSAND;

				// 非一字板，23板，昨日开盘涨幅[8,9]
				bool notYizi_23_8pre = (!jinRiYiZiBanFlag) && (analyProty.continueDay < 3) && (analyProty.zuoRiKaiPanZhangFu > 8.0) && (analyProty.zuoRiKaiPanZhangFu < 8.99);

				// 昨日开盘涨幅大于4，今日涨幅小于9的首板
				bool shouBan_gaoKai_flag = (analyProty.zuoRiKaiPanZhangFu > shouBanZhangFuMax) && (analyProty.zhangFu < shouBan34ZfMax) && (analyProty.continueDay < 2);

				// 昨日一字板，成交大于涨停封单
				if (zuoRiyiZiBan_Flag && (analyProty.zuoRiZongJinE > analyProty.limitUpMoney) && ((analyProty.zhangFu < 9.0) || (analyProty.limitUpMoney < zuoRiYiZi_fangLiang_bigLimit)))
				{
					if (!zuoRiYiZi_bigDeal_bigDianDan)
					{
						continue;
					}
				}
				// 昨日一字板，成交大于涨停封单，今日继续一字板
				//if (zuoRiyiZiBan_Flag && jinRiYiZiBanFlag && (analyProty.zuoRiZongJinE > analyProty.limitUpMoney) && (analyProty.continueDay == 2) && (analyProty.dianDanJinE < 4500.0))
				if (zuoRiyiZiBan_Flag && jinRiYiZiBanFlag && (analyProty.zuoRiZongJinE > analyProty.limitUpMoney) && (analyProty.continueDay == 2) && (analyProty.zuoRiZongJinE > 280.0 * ONE_MILLION))
				{
					if (!zuoRiYiZi_bigDeal_bigDianDan)
					{
						continue;
					}
				}
				// 昨日一字板，成交大于涨停封单
				if (zuoRiyiZiBan_Flag && (analyProty.zuoRiZongJinE > analyProty.limitUpMoney) && ((analyProty.zuoRiZongJinE > 250.0 * ONE_MILLION) || (analyProty.limitUpMoney < zuoRiYiZi_fangLiang_bigLimit)) && (analyProty.dianDanJinE < 8000.0)) //280.0   //10000.0
				{
					if (!zuoRiYiZi_bigDeal_bigDianDan)
					{
						continue;
					}
				}

				// 昨日T字板，振幅小于10，不能下水
				if (zuoRiyiZiBanTFlag
					&& (((analyProty.zuoRiZhenFu > 10.5) && (analyProty.zuoRiZhangFu < 12.0)) 
						|| ((analyProty.zuoRiZhenFu > 15.5) && (analyProty.zuoRiZhangFu > 15.0))))
				{
					continue;
				}

				// 金龙汽车20240814
				if (((analyProty.zuoRiZhenFu - analyProty.zuoRiZhangFu) > 9.0) && (analyProty.continueDay == 1) && (analyProty.zuoRiKaiPanZhangFu > -3.5)) //九阳股份20261118
				{
					std::cout << "首板振幅大于19，且昨日开盘较高，" << analyProty.name << std::endl;
					fprintf(rstFp, "首板振幅大于19，且昨日开盘较高， %s\n", analyProty.name);
					continue;
				}

				if (zuoRiLimitUpMoney > analyProty.limitUpMoney)
				{
					continue;
				}
				// 昨日竞价金额大于50万
				/*if (10.0 * TENTHOUSAND > analyProty.preJingJiaZongJinE)
				{
					continue;
				}*/

				if ((!jinRiYiZiBanFlag) && (analyProty.zhangTingBan > -150.0))
				{
					continue;
				}

				float notYiZi_dianDan_per_day = 0.0;
				float notYiZi_bigDeal_dianDan_per_day = 0.0;
				switch (analyProty.continueDay)
				{
				case 1:
					notYiZi_dianDan_per_day = 0.0;
					break;
				case 2:
					notYiZi_dianDan_per_day = 297.0; //中视传媒20230510
					break;
				case 3:
					notYiZi_dianDan_per_day = 450.0;
					notYiZi_bigDeal_dianDan_per_day = 250.0;
					break;
				case 4:
					notYiZi_dianDan_per_day = 600.0;
					notYiZi_bigDeal_dianDan_per_day = 400.0;
					break;
				case 5:
					notYiZi_dianDan_per_day = 1050.0;
					notYiZi_bigDeal_dianDan_per_day = 400.0;
					break;
				case 6:
					notYiZi_dianDan_per_day = 1100.0;
					notYiZi_bigDeal_dianDan_per_day = 400.0;
					break;
				case 7:
					notYiZi_dianDan_per_day = 1400.0;
					notYiZi_bigDeal_dianDan_per_day = 400.0;
					break;
				case 8:
					notYiZi_dianDan_per_day = 1600.0;
					notYiZi_bigDeal_dianDan_per_day = 400.0;
					break;
				default:
					notYiZi_dianDan_per_day = 1700.0;
					notYiZi_bigDeal_dianDan_per_day = 400.0;
					break;
				}
				notYiZi_dianDan_per_day += dianDanThreshold;
				notYiZi_bigDeal_dianDan_per_day += dianDanThreshold;

				// 昨日非一字，封单大于成交，剔除庄股
				if (!zuoRiyiZiBan_Flag)
				{
					if (analyProty.limitUpMoney > analyProty.zuoRiZongJinE)
					{
						continue;
					}
				}
				// 昨日一字，成交大于7亿
				if (zuoRiyiZiBan_Flag)
				{
					if ((700.0 * ONE_MILLION < analyProty.zuoRiZongJinE) && (analyProty.continueDay == 1) && (analyProty.zhangFu < 9.0)) // 山子高科
					{
						continue;
					}
				}
				// 7板，大成交大垫单
				//if ((!zuoRiyiZiBanTFlag) && (analyProty.continueDay >= 7) && ((analyProty.dianDanJinE < dianDanBigThreshold) || (jingJiaJinEThreshould > analyProty.zongJinE))) // 津药药业
				//if ((analyProty.continueDay >= 7) && (!jinRiYiZiBanFlag) && ((analyProty.dianDanJinE < dianDanBigThreshold) || (jingJiaJinEThreshould > analyProty.zongJinE))) // 津药药业
				if ((analyProty.continueDay >= 7) && (!jinRiYiZiBanFlag) && (!zuoRiyiZiBan_Flag) && ((analyProty.dianDanJinE < 4900.0) || (6700 * TENTHOUSAND > analyProty.zongJinE) || (analyProty.weiBi < -45.0))) // 津药药业20260408
				{
					// 西藏旅游20250730
					continue; // 圣龙股份  科森科技20240905
				}
				if((analyProty.continueDay >= 7) && jinRiYiZiBanFlag && (analyProty.zhangTingBan < 59.9)) //合富中国20251106
				{
					continue;
				}

				if (
					(((analyProty.zuoRiKaiPanZhangFu + analyProty.zuoRiZhenFu) > 19.0) && (analyProty.zuoRiZhangFu < 15.0) && (analyProty.zuoRiKaiPanZhangFu < 6.0) && (analyProty.zuoRiKaiPanZhangFu > 3.9)) // 主板
					|| (((analyProty.zuoRiKaiPanZhangFu + analyProty.zuoRiZhenFu) > 29.0) && (analyProty.zuoRiZhangFu > 15.0) && (analyProty.zuoRiKaiPanZhangFu < 6.0)) // 创业板
					)
				{
					continue; // 日久光电 龙头股份 华电辽能 日出东方20241118
				}

				if (
					((analyProty.continueDay == 1) && (analyProty.zuoRiKaiPanZhangFu > 5.0) && (analyProty.zuoRiKaiPanZhangFu < 10.0) && (!zuoRiyiZiBan_Flag) && (analyProty.zuoRiZhangFu > 15.0) &&
						(!jinRiYiZiBanFlag) && (analyProty.zhangFu > 15.0) && (!dianDanBig_chengJiaoBig_flag)) // 创业板
					)
				{
					continue; // 中威电子20240605 广生堂20240813
				}

				if (
					((analyProty.continueDay == 1) && (!zuoRiyiZiBan_Flag) && (analyProty.zuoRiZhangFu > 15.0) &&
						(!jinRiYiZiBanFlag) && (analyProty.zhangFu > 15.0) && (!dianDanBig_chengJiaoBig_flag) && (analyProty.weiBi > 50.0)) // 创业板
					)
				{
					continue; // 斯菱股份20240603 联合化学20261118
				}

				for (int ztPreIdx = 0; ztPreIdx < zhangTingVecPre.size(); ztPreIdx++)
				{
					string ztCode = zhangTingVecPre[ztPreIdx].code;
					string::size_type index;
					index = indCode.find(ztCode);
					if ((index != string::npos)
						&& (((analyProty.zuoRiZhenFu - analyProty.zuoRiZhangFu) < zhenFuChaThreshould) || // 昨日连板最低点-5左右
							(((analyProty.continueDay == 1) //|| (analyProty.zuoRiKaiPanZhangFu < 4.5)
								|| ((analyProty.dianDanJinE > dianDanBigThreshold) && (jingJiaJinEThreshould < analyProty.zongJinE)))))
							//&& ((analyProty.zuoRiZhenFu - analyProty.zuoRiZhangFu) < 9.0)) //九阳股份20261118
						)
						//if (!strcmp(zhangTingVecPre[ztPreIdx].code, indCode.c_str()))
					{
						bool normal_sel_flag = false;
						bool bigDeal_sel_flag = false;
						bool bigDiandan_sel_flag = false;
						bool yiziBigdeal_sel_flag = false;
						bool yiziMayOpen_sel_flag = false;
						bool yiziFengChengBi_sel_flag = false;

						// 金龙羽20260916
						bool shouBanGaoKai_noBig_flag = (!zuoRiyiZiBanTFlag) && (analyProty.continueDay == 1) && (analyProty.zuoRiKaiPanZhangFu > 6.0) && (analyProty.zuoRiKaiPanZhangFu < 9.0) && (analyProty.dianDanJinE < 4000.0) && (jingJiaJinEThreshould > analyProty.zongJinE);
						// 中视传媒20260915
						bool zuoRiGaoKai_fanLv_flag = (!zuoRiyiZiBanTFlag) && ((analyProty.zuoRiZhenFu - analyProty.zuoRiZhangFu) > 1.0) && (analyProty.zuoRiKaiPanZhangFu > 7.9) && (analyProty.dianDanJinE < 4000.0) && (jingJiaJinEThreshould > analyProty.zongJinE);
						// 云煤能源 20260911  正丹股份20240412
						bool zuoRiGaoKai9_jinRi9_flag = (!zuoRiyiZiBanTFlag) && (!jinRiYiZiBanFlag) && (analyProty.zhangFu > 9.0) && (analyProty.zhangFu < 10.9) && (analyProty.zuoRiKaiPanZhangFu > 9.0) && (analyProty.zuoRiKaiPanZhangFu > analyProty.zhangFu) && (analyProty.dianDanJinE < 4000.0) && (jingJiaJinEThreshould > analyProty.zongJinE);

						//  一进二，前一日开盘涨幅区间排除[3,4]，涨幅小于8.99
						bool yi2er_34_flag = (analyProty.zuoRiKaiPanZhangFu > shouBanZhangFuMin) && (analyProty.zuoRiKaiPanZhangFu < shouBanZhangFuMax) && (analyProty.continueDay == 1);

						if ((jingJiaJinE_flag) &&
							(!shouBanGaoKai_noBig_flag) &&
							(!zuoRiGaoKai_fanLv_flag) &&
							(!zuoRiGaoKai9_jinRi9_flag) &&
							(limitOpenThreshould > analyProty.limitOpenCount) &&
							(zuoRiLimitUpMoney < analyProty.limitUpMoney) &&
							(!shouBan_gaoKai_flag) &&
							(!notYizi_23_8pre) &&
							//(analyProty.guXingPingFen > 30.0) &&
							//(jingJiaChaThreshould < (analyProty.zhangFu - analyProty.zuoRiKaiPanZhangFu)) &&
							//(1 == analyProty.banKuaiFirstFlag) &&
							(analyProty.weiBi > weiBiThreshold) &&
							//(!erban8_2to3) &&
							((analyProty.weiBi < weiBiMaxThreshold) || (analyProty.weiBi > weiBiMaxThresholdUpperLimit) || (jinRiYiZiBanFlag) || zhangTingJia_bigWeibi || 
								((analyProty.zuoRiZhangFu > 15.0) && (analyProty.zhangFu > 9.9) && (analyProty.continueDay == 1))) && //瑞纳智能20240627

							(!(zuoRiyiZiBanTFlag && (analyProty.continueDay == 1))) && // 一进二首板非一字或T字
							(!(zuoRiyiZiBan_Flag && (analyProty.continueDay == 3))) && // 三进四首板非一字
							(!((analyProty.zuoRiKaiPanZhangFu > shouBanZhangFuMin) && (analyProty.zuoRiKaiPanZhangFu < shouBanZhangFuMax) && (analyProty.zhangFu < shouBan34ZfMax) && (analyProty.continueDay == 1))) && // 一进二，前一日开盘涨幅区间排除[3,4]，涨幅小于8.99
							(!yi2er_34_flag) &&
							(!dianDanBig_2YiziTo3_flag) && // 二进三，二板非一字
							(!erDayu5_sanXiaoyu9_2To3_flag) &&
							(atoi(analyProty.lastLimitTime) < lastLimitTimeThreshould) &&
							//((analyProty.zuoRiKaiPanZhangFu < zuoRiKaiPanZfMax) || (analyProty.continueDay > 1)) &&
							((analyProty.zuoRiKaiPanZhangFu < zuoRiKaiPanZfMax) || (analyProty.zuoRiKaiPanZhangFu > zuoRiKaiPanZfMinCeil) || (analyProty.continueDay > 1)) &&
							((analyProty.preJingJiaZongJinE - jingJiaJinEChaThreshould * TENTHOUSAND < analyProty.zongJinE) || ((jingJiaJinEChaRatio < analyProty.zongJinE / analyProty.preJingJiaZongJinE) && (analyProty.zongJinE > 5000.0 * TENTHOUSAND))) &&
							((analyProty.dianDanJinE > notYiZi_dianDan_per_day) && notYizi_bigWeibi_flag))
						{
							normal_sel_flag = true;
						}

						// 23板，昨日一字，大成交，大垫单
						bool dianDanBig_dealBig_2YiziTo3_flag = (zuoRiyiZiBan_Flag && (analyProty.continueDay == 2) && (analyProty.zhangFu > 5.0) &&
							((analyProty.zongJinE / analyProty.ziYouLiuTongShiZhi < 0.05) || 
								((analyProty.zhangFu > 9.0) && (analyProty.zongLiuRuBiLiuTong > 0.008))) && // 荣联科技20230912 冰山冷热20261015
							(analyProty.dianDanJinE > 4000.0) && (23000.0 * TENTHOUSAND < analyProty.zongJinE) && (32000.0 * TENTHOUSAND > analyProty.zongJinE) && (190.0 * ONE_MILLION > analyProty.zuoRiZongJinE)); // 华贸物流
						// 大成交
						if ((jingJiaJinEThreshould < analyProty.zongJinE) &&
							((analyProty.dianDanJinE > notYiZi_bigDeal_dianDan_per_day) && notYizi_bigWeibi_flag) &&
							//(analyProty.preJingJiaZongJinE < analyProty.zongJinE) &&
							(analyProty.zhangFu > kaiPanZfBigDealThreshould) &&
							(analyProty.weiBi > weiBiThreshold) &&
							((!shouBan_gaoKai_flag) || zuoRiYiZi_bigDeal_bigDianDan || zuoRiyiZiBanT_bigDeal_bigDianDan) &&
							((analyProty.weiBi < weiBiMaxThresholdBigDeal) || (analyProty.weiBi > weiBiMaxThresholdUpperLimit) || zhangTingJia_bigWeibi || (jinRiYiZiBanFlag) || ((analyProty.dianDanJinE > dianDanBigThreshold) && (analyProty.weiBi < weiBiMaxThresholdBigDealMax))) &&
							(!(zuoRiyiZiBanTFlag && (analyProty.continueDay == 1)) || bigDeal_and_Diandan) && // 一进二首板非一字或T字
							(!((analyProty.zuoRiKaiPanZhangFu > shouBanZhangFuMin) && (analyProty.zuoRiKaiPanZhangFu < shouBanZhangFuMax) && (analyProty.zhangFu < shouBan34ZfMax) && (analyProty.continueDay == 1)) || bigDeal_and_Diandan) && // 一进二，前一日开盘涨幅区间排除[3,4]，涨幅小于8.99
							
							((!yi2er_34_flag) || bigDeal_and_Diandan) && //(!(zuoRiyiZiBan_Flag && (analyProty.continueDay == 2) && ((jingJiaJinEThreshould > analyProty.zongJinE) || (analyProty.dianDanJinE < dianDanBigThreshold))) || bigDeal_and_Diandan) && // 二进三，二板非一字
							(((!dianDanBig_2YiziTo3_flag && (analyProty.weiBi < 20.0))) || bigDeal_and_Diandan || dianDanBig_dealBig_2YiziTo3_flag) && // 二进三，二板非一字
							((analyProty.zhangFu > analyProty.zuoRiKaiPanZhangFu)
								|| (jinRiYiZiBanFlag)
								|| (analyProty.dianDanJinE > dianDanBigThreshold)
								|| (analyProty.zongJinE > analyProty.preJingJiaZongJinE)
								|| (analyProty.zhangFu > kaiPanZfMax))
							//(analyProty.zuoRiKaiPanZhangFu < zuoRiKaiPanZfMax)
							)
						{
							bigDeal_sel_flag = true;
						}
								
						// 竞价垫单较多
						if ((jingJiaJinE_flag) &&
							(analyProty.zhangFu > analyProty.zuoRiKaiPanZhangFu) &&
							(analyProty.dianDanJinE > dianDanBigThreshold) &&
							((analyProty.weiBi < weiBiMaxThresholdBigDeal) || (analyProty.weiBi > weiBiMaxThresholdUpperLimit) || (jinRiYiZiBanFlag) || zhangTingJia_bigWeibi) &&
							(!(zuoRiyiZiBanTFlag && (analyProty.continueDay == 1)) || bigDeal_and_Diandan) && // 一进二首板非一字或T字
							(!((analyProty.zuoRiKaiPanZhangFu > shouBanZhangFuMin) && (analyProty.zuoRiKaiPanZhangFu < shouBanZhangFuMax) && (analyProty.zhangFu < shouBan34ZfMax) && (analyProty.continueDay == 1)) || bigDeal_and_Diandan) && // 一进二，前一日开盘涨幅区间排除[3,4]，涨幅小于8.99
							(!yi2er_34_flag) &&
							(!(zuoRiyiZiBan_Flag && (analyProty.continueDay == 2) && ((jingJiaJinEThreshould > analyProty.zongJinE) || (analyProty.dianDanJinE < dianDanBigThreshold))) || bigDeal_and_Diandan) && // 二进三，二板非一字
							(jingJiaJinEThreshould < analyProty.zongJinE)
							//(analyProty.zhangTingBan * TENTHOUSAND * ONE_HUNDRED > jingJiaJinEThreshould)
							)
						{
							bigDiandan_sel_flag = true;
						}
							
						// 竞价垫单较多,大成交，一字板
						if ((jingJiaJinEThreshould < analyProty.zongJinE) &&
							(zuoRiJinRi_yiZi_fangliang_or_weibi) &&
							//(analyProty.guXingPingFen > 20.0) &&
							(analyProty.zhangTingBan > zhangTingBanMinThreshold) &&
							((analyProty.zhangTingBan * DIVIDE / analyProty.ziYouLiuTongShiZhi > 0.9) || (analyProty.continueDay > 1)) && // 一进二一字板，封单/流通大于门限
							(!((analyProty.zongJinE / (analyProty.zhangTingBan * ONE_MILLION) > 5.0) && (analyProty.continueDay > 3))) && // 四板以上竞价爆量剔除
							//(!(zuoRiyiZiBanTFlag && (analyProty.continueDay == 1))) && // 一进二首板非一字或T字
							(jinRiYiZiBanFlag &&
								//(analyProty.zhangFu > analyProty.zuoRiKaiPanZhangFu) &&
								((!zuoRiyiZiBanTFlag) ||
									(analyProty.continueDay > 2) ||
									(((analyProty.zhangTingBan > jinRiJingJiaLimitUpMoney) || (analyProty.zhangTingBan * DIVIDE / analyProty.ziYouLiuTongShiZhi) > zhangTingBanBiLiuTongThreshould) &&
										(analyProty.continueDay > 1))) &&
								(analyProty.dianDanJinE > yiZiBanDianDanBigThreshold))
							)
						{
							yiziBigdeal_sel_flag = true;
						}
							
						// 一字板，竞价成交额比封单额接近，可能开板
						// 一字板，竞价成交额比封单额接近，可能开板
						if(jinRiYiZiBanFlag &&
							(zuoRiJinRi_yiZi_fangliang_or_weibi) &&
							//(analyProty.guXingPingFen > 20.0) &&
							// 非一字板，或者 一字板封单大 且 前一日成交小于  首板
							((!zuoRiyiZiBan_Flag) || (jingJiaJinEThreshould < analyProty.zongJinE) || ((analyProty.zhangTingBan > yiZiBan_bigFengDan) && (analyProty.zuoRiZongJinE < 200.0 * ONE_MILLION) && (analyProty.continueDay < 3))) &&
							//(!zuoRiyiZiBan_Flag) &&
							//(analyProty.zhangTingBan > yiZiBanLimitUpMoneyThreshold) &&
							(analyProty.zhangTingBan > zhangTingBanMinThreshold) &&
							(!((analyProty.zongJinE / (analyProty.zhangTingBan * ONE_MILLION) > 5.0) && (analyProty.continueDay > 3))) && // 四板以上竞价爆量剔除
							(analyProty.dianDanJinE > dianDanThreshold) &&
							(((analyProty.zongJinE > (analyProty.zhangTingBan * ONE_MILLION) * 0.3) && (analyProty.zhangTingBan > zhangTingBanMaxThreshold) && (analyProty.continueDay != 2))
								|| ((10000.0 * TENTHOUSAND < analyProty.zongJinE) && (18500.0 * TENTHOUSAND > analyProty.zongJinE) && (analyProty.continueDay == 1))
								|| ((jingJiaJinEThreshould < analyProty.zongJinE) && (analyProty.continueDay > 1))
								|| ((10000.0 * TENTHOUSAND < analyProty.zongJinE) && (45.0 < analyProty.zhangTingBan) && (analyProty.continueDay == 1))))
						/*(jinRiYiZiBanFlag &&
							//(analyProty.zhangTingBan > yiZiBanLimitUpMoneyThreshold) &&
							(analyProty.zhangTingBan > 2.0) &&
							((analyProty.zhangTingBan * DIVIDE / analyProty.ziYouLiuTongShiZhi > 0.9) || (analyProty.continueDay > 1)) && // 一进二一字板，封单/流通大于门限
							(analyProty.dianDanJinE > dianDanThreshold) &&
							((analyProty.zuoRiKaiPanZhangFu < zuoRiKaiPanZfMax) || (analyProty.zuoRiKaiPanZhangFu > zuoRiKaiPanZfMinCeil) || (analyProty.continueDay > 1)) &&
							(jingJiaJinEThreshould < analyProty.zongJinE) &&
							(analyProty.zongJinE > analyProty.zhangTingBan * ONE_MILLION * 0.33)) // 0.33 0.5*/
						{
							if (zuoRiyiZiBan_Flag && jinRiYiZiBanFlag && (analyProty.zhangTingBan < continueZhangTingBanMinThreshold))
							{
								yiziMayOpen_sel_flag = false;
							}
							else
							{
								yiziMayOpen_sel_flag = true;
							}
						}


						// 一字板，低封成比
						bool shouBan_38_flag = (analyProty.zuoRiKaiPanZhangFu < zuoRiKaiPanZfMinCeil) && (analyProty.zuoRiKaiPanZhangFu > shouBanZhangFuMin) && (analyProty.continueDay == 1);
						if (jinRiYiZiBanFlag &&
							// 非一字板，或者 一字板封单大 且 前一日成交小于  首板
							//((!zuoRiyiZiBan_Flag) || ((analyProty.zhangTingBan > yiZiBan_bigFengDan) && (analyProty.zuoRiZongJinE < 200.0 * ONE_MILLION) && (analyProty.continueDay == 1))) &&
							((!zuoRiyiZiBan_Flag) || ((analyProty.zhangTingBan > yiZiBan_bigFengDan) && (analyProty.continueDay == 1))) &&
							//(!zuoRiyiZiBan_Flag) &&
							(analyProty.guXingPingFen > 47.0) &&
							((analyProty.zhangTingBan * ONE_MILLION) / analyProty.zongJinE < 5.8) &&
							(analyProty.dianDanJinE > 2220.0 || ((analyProty.dianDanJinE > dianDanThreshold) && (analyProty.continueDay < 3))) &&
							(analyProty.zongJinE > 3610.0 * TENTHOUSAND) &&
							// 成交和涨停总金额大于
							(analyProty.zhangTingBan * ONE_MILLION + analyProty.zongJinE > 71.0 * ONE_MILLION) &&
							((analyProty.continueDay < 6) || (analyProty.zhangTingBan > yiZiBan_bigFengDan)) &&
							// 剔除反包板
							//(!(zhangTing3PreFlag && (analyProty.continueDay == 1))) &&
							((!(zhangTing3PreFlag && (analyProty.continueDay == 1))) || (analyProty.zhangTingBan > yiZiBan_bigFengDan)) &&
							(!shouBan_38_flag) &&
							(analyProty.zhangTingBan > 38.9))
							//(analyProty.zhangTingBan > 1.0))
						{
							yiziFengChengBi_sel_flag = true;
						}


						bool yizi_bigChengJiao_bigZhangTing_flag = false;
						if (jinRiYiZiBanFlag &&
							//(analyProty.zuoRiZongJinE > 350.0 * ONE_MILLION) && //400.0
							(analyProty.dianDanJinE > -200.0) &&
							(analyProty.zongJinE > 8500.0 * TENTHOUSAND) && //7500.0
							(analyProty.zongJinE < 19000.0 * TENTHOUSAND) &&
							(analyProty.zhangTingBan > 220.0) &&
							(analyProty.zhangTingBan < 450.0) &&
							((analyProty.zhangTingBan * ONE_MILLION) / analyProty.zongJinE < 5.8) &&
							(((analyProty.continueDay == 1) && (analyProty.zuoRiKaiPanZhangFu < 5.9)) ||
								(analyProty.continueDay > 1) || (zuoRiyiZiBan_Flag))
							)
						{
							if ((analyProty.continueDay > 2) && (analyProty.dianDanJinE < dianDanThreshold))
							{
								// 北化股份20250723
								yizi_bigChengJiao_bigZhangTing_flag = false;
							}
							else
							{
								// 和远气体20260611    恒宝股份20261204
								yizi_bigChengJiao_bigZhangTing_flag = true;
							}
						}

						bool yizi_erBan_bigLiuRu_flag = false;
						if (jinRiYiZiBanFlag &&
							(analyProty.dianDanJinE > 890.0) &&
							(analyProty.zongJinE < 6000.0 * TENTHOUSAND) && (analyProty.zongJinE > 3900.0 * TENTHOUSAND) &&
							(analyProty.zhangTingBan > 95.0) &&
							(analyProty.zhangTingBan < 130.0) &&
							((analyProty.zhangTingBan * ONE_MILLION) / analyProty.zongJinE < 5.8) &&
							(analyProty.continueDay == 1) && (analyProty.zuoRiKaiPanZhangFu < 3.0) && (analyProty.zongLiuRuBiLiuTong > 0.0058)
							)
						{
							// 北纬科技20261112 好当家20261113
							yizi_erBan_bigLiuRu_flag = true;
						}

						if(normal_sel_flag ||
							bigDeal_sel_flag ||
							bigDiandan_sel_flag ||
							yiziBigdeal_sel_flag ||
							yiziMayOpen_sel_flag || 
							yiziFengChengBi_sel_flag ||
							yizi_bigChengJiao_bigZhangTing_flag ||
							yizi_erBan_bigLiuRu_flag
							)
						{
							// 重复code不添加0.
							int repeatFlat = 0;
							for (int ztResultIdx = 0; ztResultIdx < resultVecZtPreMeet.size(); ztResultIdx++)
							{
								if (!strcmp(resultVecZtPreMeet[ztResultIdx].code, indCode.c_str()))
								{
									repeatFlat = 1;
									break;
								}
							}
							if (0 == repeatFlat)
							{
								//ztPreMeetSetBlock.push_back(indCode);
								resultVecZtPreMeet.push_back(analyProty);
							}
						}
						break;
					}
				}
			}

			// 打印竞价放量且垫单大的股票
			{
				int shareNum = propertyAnalyVecSort.size();
				for (int analyIdx = 0; analyIdx < shareNum; analyIdx++)
				{
					PROPERTY_t analyProty = propertyAnalyVecSort[analyIdx];
					if ((10000.0 * TENTHOUSAND < analyProty.zongJinE) 
						&& (analyProty.dianDanJinE > 6249.0) 
						&& ((analyProty.continueDay > 0) 
							|| (analyProty.zhangFu > 4.99) 
							|| ((analyProty.zhangFu > 3.99) && (analyProty.ziYouLiuTongShiZhi > 100 * DIVIDE))))
					{
						if ((analyProty.zongJinE > 100000 * TENTHOUSAND) && (analyProty.dianDanJinE < 30000) && (analyProty.continueDay >= 1)) // 海格通信，湖南黄金，天风证券
						{
							continue;
						}
						if (((analyProty.zuoRiZhenFu - analyProty.zuoRiZhangFu) > 9.0) && (analyProty.continueDay == 1))
						{
							continue;
						}
						// 昨日一字，成交小于7亿
						bool zuoRiyiZiBan_Flag = zuoRiYiZiBanJudge(analyProty);
						if (zuoRiyiZiBan_Flag)
						{
							if ((700.0 * ONE_MILLION < analyProty.zuoRiZongJinE) && (analyProty.continueDay == 1) && (analyProty.zhangFu < 9.0)) // 山子高科
							{
								continue;
							}
						}
						jingJiaBigMeetVector.push_back(analyProty);
					}
				}
				// 赋值在其他板块非第一的flag
				vector<PROPERTY_t>::iterator itFirst = proBanKuaiFirstVec.begin();
				while (itFirst != proBanKuaiFirstVec.end())
				{
					vector<PROPERTY_t>::iterator it = jingJiaBigMeetVector.begin();
					while (it != jingJiaBigMeetVector.end())
					{
						if (0 == strcmp(it->code, itFirst->code))
						{
							it->banKuaiFirstFlag = 1;
							break;
						}
						++it;
					}
					++itFirst;
				}

				struct zhangFuIndex {
					bool operator() (const PROPERTY_t& a, const PROPERTY_t& b) { return (a.zhangFu > b.zhangFu); }
				} cmpMethod_zhangFuIndex;
				std::sort(jingJiaBigMeetVector.begin(), jingJiaBigMeetVector.end(), cmpMethod_zhangFuIndex);
			}

			{
				// sort for zhangFuIndex
				struct zhangFuIndex {
					bool operator() (const PROPERTY_t& a, const PROPERTY_t& b) { return (a.zhangFu > b.zhangFu); }
				} cmpMethod_zhangFuIndex;
				std::sort(resultVecZtPreMeet.begin(), resultVecZtPreMeet.end(), cmpMethod_zhangFuIndex);

				for (int analyIdx = 0; analyIdx < resultVecZtPreMeet.size(); analyIdx++)
				{
					PROPERTY_t analyProty = resultVecZtPreMeet[analyIdx];
					string indCode = analyProty.code;
					ztPreMeetSetBlock.push_back(indCode);
				}
			}

			if (0)
			{
				//提取所属行业
				fprintf(rstFp, "行业分类------------------------------------------------------------------------------------------------------------------------\n");
				vector<limitUpReason_t> hyVec;
				hyVec.clear();
				hyVec.reserve(analyNum);
				limitupInfo.getLimitUpHy(propertyAnalyVec, hyVec, newShareCodeVec);

				//排序并打印结果
				limitupInfo.limitShareSort(rstFp, excelReadWrite, hyVec, resultSetBlock, fileIndex, propertyAnalyVecBlock, proBanKuaiFirstVec, flag_guXinZhengShu);
			}

			//保存连续涨停数据
			limitupInfo.continueLimitSave(propertyAnalyVec, limitTodayVec);
		}
		fprintf(rstFp, "------------------------------------------------------------------------------------------------------------------------\n");
		//print 最新
		if (iFile == fileIndex)
		{

			resultSet.clear();

			fprintf(rstFp, "%s 按大单净额排序\n", outFile);
			propertyVecJingLiuRu[vecIndex] = propertyV[vecIndex];
			//std::sort(propertyVecJingLiuRu[vecIndex].begin(), propertyVecJingLiuRu[vecIndex].end(), compZiJinFuseDaDanJingE);	
			//shareSelectZDZ(rstFp, propertyVecJingLiuRu[vecIndex], ddeSelectCount, zijinSelectCount, zhuliSelectCount, resultSet);

			//shareSelectFinal(rstFp, propertyVecJingLiuRu[vecIndex]);
			//按净流入排序
			/*fprintf(rstFp, "按净流入排序\n");
			propertyVecJingLiuRu[vecIndex] = propertyV[vecIndex];
			std::sort(propertyVecJingLiuRu[vecIndex].begin(), propertyVecJingLiuRu[vecIndex].end(), compZiJinFuseJingLiuRu);
			shareSelectZDZ(rstFp, propertyVecJingLiuRu[vecIndex], ddeSelectCount, zijinSelectCount, zhuliSelectCount, resultSet);*/
		}

		{
			//昨日涨停统计
			fprintf(rstFp, "\n%s 昨日涨停开盘统计----------------------------------------------------------\n", outFile);
			vector<PROPERTY_t> propertyAnalyVecTongJi = propertyAnalyVec;
			struct fengBanJinE {
				bool operator() (const PROPERTY_t& a, const PROPERTY_t& b) { return (a.zhangTingBan > b.zhangTingBan); }
			} cmpMethodFengBanJinE;
			stable_sort(propertyAnalyVecTongJi.begin(), propertyAnalyVecTongJi.end(), cmpMethodFengBanJinE);
			int num = propertyAnalyVecTongJi.size();
			float averageIncrease = 0.0;
			int   codeCount = 0;
			int   zhangCount = 0;
			int   dieCount = 0;
			int   zuoRiYiZiCount = 0;
			int   stCount = 0;
			int   yiZiBanCount = 0;
			int   xinGuCount = 0;

			//连板统计
			float conAvgIncrease = 0.0;
			int   conZhangCount = 0;
			for (int i = 0; i < num; i++)
			{
				PROPERTY_t& analyProty = propertyAnalyVecTongJi[i];
				if (analyProty.continueDay > 1
					&& (0 != strcmp(analyProty.limitReason, NEW_SHARE.c_str()))
					&& (0 != strcmp(analyProty.limitReason, NEW_SHARE_ON.c_str()))
					)
				{
					string name = analyProty.name;
					std::size_t found = name.find("ST");
					if (found != std::string::npos) {}//剔除ST股的统计
					else
					{
						conAvgIncrease += analyProty.zhangFu;
						++conZhangCount;
					}
				}
				if (
					(true == yiZiBanJudge(analyProty))
					&& (0 != strcmp(analyProty.limitReason, NEW_SHARE.c_str()))
					&& (0 != strcmp(analyProty.limitReason, NEW_SHARE_ON.c_str()))
					&& ((yiZiBanCount - xinGuCount) < 6)
					)
				{
					shareSelectPrint(rstFp, analyProty, propertyAnalyVecPre);
				}
				zhangFuSummarize(analyProty, zhangCount, dieCount, yiZiBanCount, xinGuCount, stCount, averageIncrease, codeCount);
			}
			float shangZhangLv = (float)zhangCount / (float)(zhangCount + dieCount);
			float avgZhang = averageIncrease / (float)codeCount;
			fprintf(rstFp, "\n今日一字开盘:%d, 上涨率:%5.2f, 平均涨幅:%5.2f, 上涨数:%d, 下跌数:%d, 新股:%d, 连续一字板:%d, ST股数:%d\n\n",
				yiZiBanCount, shangZhangLv, avgZhang, zhangCount, dieCount, xinGuCount, zuoRiYiZiCount, stCount);

			fprintf(rstFp, "连板涨幅::%5.2f, 昨日连板个数:%d\n", conAvgIncrease / float(conZhangCount), conZhangCount);

			summary.avgZhang = avgZhang;
			summary.zhangCount = zhangCount;
			summary.dieCount = dieCount;
			summary.yiZiBanCount = yiZiBanCount;
			summary.xinGuCount = xinGuCount;
			summary.zuoRiYiZiCount = zuoRiYiZiCount;
			summary.stCount = stCount;
			summary.conAvgIncrease = conAvgIncrease;
			summary.conZhangCount = conZhangCount;


			/*if (avgZhang > 1.5)
			{
				fprintf(rstFp, "可操作\n");
			}
			else
			{
				fprintf(rstFp, "………………………………………………………………………………………………谨慎！！！！！\n");
			}*/
		}

		{
			/*fprintf(rstFp, "总流出排序------------------------------------------------------------------------------------------------------------------------\n");

			struct jingJiaLiuChu {
				bool operator() (const PROPERTY_t &a, const PROPERTY_t &b) { return (a.zongLiuChuBiLiuTong > b.zongLiuChuBiLiuTong); }
			} compZiJinFuseDaDanJingE;
			std::sort(propertyVecJingLiuRu[vecIndex].begin(), propertyVecJingLiuRu[vecIndex].end(), compZiJinFuseDaDanJingE);
			//propertyVecChuBubbleSort(propertyVecJingLiuRu[vecIndex]);
			for (int i = 0; i < 15; i++)
			{
				PROPERTY_t &analyProty = propertyVecJingLiuRu[vecIndex][i];
				if (
					(analyProty.zhangFu > 0)
					&& (analyProty.zijinIdx < 30)
					)
				{
					shareSelectPrint(rstFp, analyProty, propertyAnalyVecPre);
				}
			}*/
			//shareSelectFinal(rstFp, propertyVecJingLiuRu[vecIndex]);

			fprintf(rstFp, "总流入排序-----------------\n");
			resultSet.clear();
			resultSetWbgk.clear();
			//加入持仓股
			int analySize = independentAnalyVec.size();
			for (int analyIdx = 0; analyIdx < analySize; analyIdx++)
			{
				string indCode = independentAnalyVec[analyIdx].code;
				resultSet.push_back(indCode);
			}
			//打印排第一的票
			selectFirstShare(
				fileIndex,
				rstFp,
				buyFp,
				programBuyProty,
				programFindFlag,
				propertyAnalyVec,
				propertyAnalyVecSort,
				propertyAnalyVecPre,
				resultSet,
				resultSetWbgk,
				resultVecWbgk,
				propertyAnalyVecBlock);

			fclose(buyFp);

			/*
			if (1 == fileIndex)
			{
				ExcelRwC excelReadWrite;
				excelReadWrite.excelWriteRowC(dateNow, propertyAnalyVecBlock, summary);
			}*/
		}


		if (1 == fileIndex)
		{
			excelReadWrite.excelRowIndex;
			excelReadWrite.writeExcelSheet(resultVecWbgk, flag_guXinZhengShu);

			//插入标题
			excelReadWrite.excelRowIndex++;
			char excelHeaderSymbol = excelReadWrite.excelWriteHeaderC(excelReadWrite.rgMyRge);

			// 标记符合条件中竞价最大成交个股
			float max_deal_jingjia = 0;
			int maxDeal_index = 0;
			int maxDeal_size = resultVecZtPreMeet.size();
			for (int analyIdx = 0; analyIdx < maxDeal_size; analyIdx++)
			{
				PROPERTY_t analyProty = resultVecZtPreMeet[analyIdx];
				bool jinRiYiZiBanFlag = yiZiBanJudge(analyProty);
				if ((!jinRiYiZiBanFlag) && (analyProty.zhangFu > 5.0) && (max_deal_jingjia < analyProty.zongJinE) && (weiBiMaxThresholdBigDeal > analyProty.weiBi))
				{
					maxDeal_index = analyIdx;
					max_deal_jingjia = analyProty.zongJinE;
				}
			}
			if (maxDeal_size > 0)
			{
				resultVecZtPreMeet[maxDeal_index].maxJingJiaDealFlag = true;
			}

			// 显示昨日涨停，今日竞价符合预期股票
			excelReadWrite.excelRowIndex++;
			excelReadWrite.writeExcelSheet(resultVecZtPreMeet, flag_guXinZhengShu);

			//需要显示的line
			int lineNumToShow = excelReadWrite.excelRowIndex;

			// 显示竞价放量且垫单大的股票
			excelReadWrite.excelRowIndex++;
			excelReadWrite.writeExcelSheet(jingJiaBigMeetVector, flag_guXinZhengShu);

			vector<PROPERTY_t> propertyAnalyVecJingJia = propertyAnalyVec;
			sortByTimeZhangfuLimitVsDealJingJia(propertyAnalyVecJingJia);

			// 赋值在其他板块非第一的flag
			vector<PROPERTY_t>::iterator itFirst = proBanKuaiFirstVec.begin();
			while (itFirst != proBanKuaiFirstVec.end())
			{
				vector<PROPERTY_t>::iterator it = propertyAnalyVecJingJia.begin();
				while (it != propertyAnalyVecJingJia.end())
				{
					if (0 == strcmp(it->code, itFirst->code))
					{
						it->banKuaiFirstFlag = 1;
						break;
					}
					++it;
				}
				++itFirst;
			}

			excelReadWrite.excelRowIndex++;
			excelReadWrite.writeExcelSheet(propertyAnalyVecJingJia, flag_guXinZhengShu);

			excelReadWrite.closeExcelSheet(lineNumToShow);
		}

		{
			//内外盘差比流通
			fprintf(rstFp, "\n%s 内外盘差比流通----------------------------------------------------------\n", outFile);
			struct neiWaiPanBiLiuTongGu {
				bool operator() (const PROPERTY_t& a, const PROPERTY_t& b) { return (a.neiWaiPanBiLiuTongGu > b.neiWaiPanBiLiuTongGu); }
			} compNeiWaiPanBiLiuTongGu;
			std::sort(propertyVecJingLiuRu[vecIndex].begin(), propertyVecJingLiuRu[vecIndex].end(), compNeiWaiPanBiLiuTongGu);
			int codeCount = 0;
			int num = propertyVecJingLiuRu[vecIndex].size();
			for (int i = 0; i < num; i++)
			{
				PROPERTY_t& analyProty = propertyVecJingLiuRu[vecIndex][i];
				if (
					(analyProty.zhangFu > 0)
					&& (analyProty.zijinIdx < 30)
					&& (analyProty.neiWaiPanBiLiuTongGu > 0.3)
					//&& (analyProty.zongLiuRuBiLiuTong > 0.002)
					)
				{
					shareSelectPrint(rstFp, analyProty, propertyAnalyVecPre);
					if (codeCount > 10)
					{
						break;
					}
					++codeCount;
				}
			}
		}
		if (1 >= fileIndex)
		{
			fprintf(rstFp, "高度板排序------------------------------------------------------------------------------------------------------------------------\n");
			vector<PROPERTY_t> propertyAnalyVecJingJia = propertyAnalyVec;
			//
			if (1 == fileIndex)
			{
				sortByTimeZhangfuGaodu(propertyAnalyVecJingJia);
			}
			else
			{
				sortByFirstLimitTimeGaodu(propertyAnalyVecJingJia);
			}

			int num = propertyAnalyVecJingJia.size();
			int countOne = 0;
			for (int i = 0; i < num; i++)
			{
				PROPERTY_t& analyProty = propertyAnalyVecJingJia[i];
				//不同梯队打印换行符
				if ((i > 1) && (propertyAnalyVecJingJia[i - 1].continueDay != propertyAnalyVecJingJia[i].continueDay))
				{
					fprintf(rstFp, "\n");
				}
				if ((0 != strcmp(analyProty.limitReason, NEW_SHARE.c_str()))
					//&&(analyProty.zongLiuRuBiZuoRiZongJinE > 0.0)
					)
				{
					shareSelectPrint(rstFp, analyProty, propertyAnalyVecPre);
				}
				if (1 == analyProty.continueDay)
				{
					countOne++;
				}
				//if ((analyProty.continueDay < 2) && (i>20))
				if (20 < countOne)
				{
					//break;
				}
			}
		}
		else
		{
			fprintf(rstFp, "持仓股------------------------------------------------------------------------------------------------------------------------\n");
			int analySize = independentAnalyVec.size();
			for (int analyIdx = 0; analyIdx < analySize; analyIdx++)
			{
				vector<PROPERTY_t>::iterator proIter = propertyAnalyVec.begin();
				while (proIter != propertyAnalyVec.end())
				{
					if (0 == strcmp(proIter->code, independentAnalyVec[analyIdx].code))
					{
						shareSelectPrint(rstFp, *proIter, propertyAnalyVecPre);
						break;
					}
					++proIter;
				}
			}
		}
		//只处理当前最新的一组数据
		iFile = 0;
		fprintf(rstFp, "------------------------------------------------------------------------------------------------------------------------\n");
		analyNum = propertyAnalyVec.size();
		int count = 0;
		for (int i = 0; i < analyNum; i++)
		{
			PROPERTY_t& analyProty = propertyAnalyVec[i];
			//shareSelectPrint(rstFp, analyProty, propertyAnalyVecPre);
			if (
				(0 != strcmp(analyProty.limitReason, NEW_SHARE.c_str()))
				&& (analyProty.weiBi > -88.9)
				&& (analyProty.zhangTingBan > -7000.0)
				&& (analyProty.zuoRiLiangBi < 4.67)
				//&& (analyProty.daDanJinBiLiuTong < 0)
				//&& (analyProty.jingJiaLiangBi > 9.90)
				&& (
					(analyProty.zijinIdx <= 1500)
					|| (
						(analyProty.zijinIdx > 1500)
						&& (analyProty.weiBi > WEIBI_MAX)
						)
					)
				&& (analyProty.limitUpMoney > 980)
				//&& (analyProty.zijinIdx < 20)
				//&& (analyProty.zongJinE > (800 * TENTHOUSAND))
				)
			{
				if ((analyProty.zhangFu < 7.0)
					&& (analyProty.zhangTingBan > -900.0)
					)
				{
					//continue;
				}
				count++;
				//shareSelectPrint(rstFp, analyProty, propertyAnalyVecPre);
			}
			if (10 < count)
			{
				//break;
			}
			if (
				(0 != strcmp(analyProty.limitReason, NEW_SHARE.c_str()))
				&& (analyProty.weiBi > -85.9)//83.0
				//&& (analyProty.zhangTingBan > -3800.0)
				//&& (analyProty.zuoRiHuanShou < 29.9)
				//&& (analyProty.zijinIdx < 499)
				//&& ((analyProty.jingJiaLiangBi / analyProty.zuoRiHuanShou) < 300.0)
				)
			{
				if (true == yiZiBanJudge(analyProty))// 一字开盘
				{
					if (
						((analyProty.zuoRiZuiGao - analyProty.zuoRiKaiPan) < FLT_MIN)//昨日一字板
						&& (analyProty.zuoRiZhenFu < FLT_MIN)
						)
					{
						if (
							(analyProty.zuoRiHuanShou > 2.99)
							|| (analyProty.jingJiaLiangBi > 200.0)
							)
						{
							continue;
						}
					}
					if (
						(analyProty.zuoRiHuanShou > 7.9)
						&& (analyProty.zhangTingBan < 1000.0)
						)
					{
						continue;
					}
				}
				/*if (
					(analyProty.weiBi < WEIBI_MAX) //基本一字开盘
					&& (analyProty.jingJiaLiangBi > 300.0)
					&& ((analyProty.zhangFu > ((round)(analyProty.zuoShou * 110.0-0.5)) / 100.0))
					)
				{
					continue;
				}*/
				if (
					((analyProty.zuoRiZuiGao - analyProty.zuoRiKaiPan) < FLT_MIN)//昨日一字板
					&& (analyProty.zuoRiZhenFu < FLT_MIN)
					)
				{
					if (
						(analyProty.zuoRiHuanShou > 6.99)
						|| (analyProty.jingJiaLiangBi > 400.0)
						|| (analyProty.zhangTingBan < -7000.0)
						)
					{
						continue;
					}
					if (
						(analyProty.zuoRiHuanShou > 1.99)
						&& (analyProty.jingJiaLiangBi > 80.0)
						)
					{
						continue;
					}
				}
				//shareSelectPrint(rstFp, analyProty, propertyAnalyVecPre);
			}
		}
		fprintf(rstFp, "\n");
	}

	//暂时屏蔽大单持续流入选项
	if (0)
	{
		int startIndex = 0;
		PROPERTY_t property = propertyV[0][0];
		vector<std::string> selectStrVec;
		shareFuseSelect(startIndex, property, propertyV, selectStrVec);
	}

	fprintf(rstFp, "\n");
	fclose(rstFp);

	if (1 == fileIndex)
	{
		string strFileName = resultFileName;
		string subName = strFileName.substr(9, 9);
		if (0 != strcmp(subName.c_str(), "result_zt"))
		{
			/*tdxBlockAppend(zxgTdxFileName, resultSet);
			tdxBlockModify(tjxgTdxFileName, resultSet);

			tdxBlockAppend(zxgTdxFileName_multi, resultSet);
			tdxBlockModify(tjxgTdxFileName_multi, resultSet);

			tdxBlockAppend(zxgTdxFileName_hongta, resultSet);
			tdxBlockModify(tjxgTdxFileName_hongta, resultSet);*/

			std::vector<std::string> resultZxgSet;
			resultZxgSet.reserve(500);
			resultZxgSet.clear();

			//加入第一个持仓股到自选股前
			int analySize = independentAnalyVec.size();
			if (analySize > 0)
			{
				string indCode = independentAnalyVec[0].code;
				resultZxgSet.push_back(indCode);
			}

			//加入昨日涨停，今日竞价符合预期
			analySize = ztPreMeetSetBlock.size();
			for (int analyIdx = 0; analyIdx < analySize; analyIdx++)
			{
				resultZxgSet.push_back(ztPreMeetSetBlock[analyIdx]);
			}
			//resultZxgSet = ztPreMeetSetBlock;

			//加入一字开盘的股票到自选股
			{
				vector<PROPERTY_t> yiZiBanTodayPropertyAnalyVec;
				vector<PROPERTY_t>& propertyAnalyVecSort = propertyV[0];
				getYiZiBanToday(propertyAnalyVecSort, yiZiBanTodayPropertyAnalyVec);
				// sort for zhangTingBanIndex
				struct zhangTingBanIndex {
					bool operator() (const PROPERTY_t& a, const PROPERTY_t& b) { return ((a.zhangTingBan / a.ziYouLiuTongShiZhi) > (b.zhangTingBan / b.ziYouLiuTongShiZhi)); }
				} cmpMethod_zhangTingBanIndex;
				std::sort(yiZiBanTodayPropertyAnalyVec.begin(), yiZiBanTodayPropertyAnalyVec.end(), cmpMethod_zhangTingBanIndex);
				int analyNum = yiZiBanTodayPropertyAnalyVec.size();
				for (int i = 0; i < analyNum; i++)
				{
					PROPERTY_t& analyProty = yiZiBanTodayPropertyAnalyVec[i];
					resultZxgSet.push_back(analyProty.code);
				}
			}

			//加入持仓股到自选股前
			analySize = independentAnalyVec.size();
			for (int analyIdx = 0; analyIdx < analySize; analyIdx++)
			{
				string indCode = independentAnalyVec[analyIdx].code;
				resultZxgSet.push_back(indCode);
			}
			resultZxgSet.insert(resultZxgSet.end(), resultSetBlock.begin(), resultSetBlock.end());

			//tdxBlockAppend(zxgTdxFileName, resultSetBlock);
			tdxBlockModify(zxgTdxFileName, resultZxgSet);
			tdxBlockModify(tjxgTdxFileName, resultSetBlock);

			//tdxBlockAppend(zxgTdxFileName_multi, resultSetBlock);
			tdxBlockAppend(zxgTdxFileName_multi, resultZxgSet);
			tdxBlockModify(tjxgTdxFileName_multi, resultSetBlock);

			//tdxBlockAppend(zxgTdxFileName_hongta, resultSetBlock);
			tdxBlockAppend(zxgTdxFileName_hongta, resultZxgSet);
			tdxBlockModify(tjxgTdxFileName_hongta, resultSetBlock);

			//修改早盘竞价板块
			tdxBlockModify(zpjjTdxFileName, resultSetBlock);
			tdxBlockModify(zpjjTdxFileName_multi, resultSetBlock);
			tdxBlockModify(zpjjTdxFileName_hongta, resultSetBlock);

			//修改创业板早盘竞价
			tdxBlockModify(cybzpjjTdxFileName, chuangyebanSetBlock);
			tdxBlockModify(cybzpjjTdxFileName_multi, chuangyebanSetBlock);
			tdxBlockModify(cybzpjjTdxFileName_hongta, chuangyebanSetBlock);

			//修改未板高开板块
			tdxBlockModify(wbgkTdxFileName, resultSetWbgk);
			tdxBlockModify(wbgkTdxFileName_multi, resultSetWbgk);
			tdxBlockModify(wbgkTdxFileName_hongta, resultSetWbgk);

			//修改昨日涨停，今日竞价符合预期
			tdxBlockModify(ztpremeetTdxFileName, ztPreMeetSetBlock);
		}
	}

	time_t rawtime;
	struct tm* ptminfo;
	time(&rawtime);
	ptminfo = localtime(&rawtime);
	float time_hour_min = (float)ptminfo->tm_hour + (float)ptminfo->tm_min / 100.0;
	if ((15 < time_hour_min) || (9.14 > time_hour_min))
	{
		string strFileName = resultFileName;
		string subName = strFileName.substr(9, 9);
		if (0 != strcmp(subName.c_str(), "result_zt"))
		{
			tdxBlockModify(bkjeTdxFileName, resultSetBlock);
			tdxBlockModify(bkjeTdxFileName_multi, resultSetBlock);
			tdxBlockModify(bkjeTdxFileName_hongta, resultSetBlock);

			//修改创业板早盘竞价
			tdxBlockModify(cybzpjjTdxFileName, chuangyebanSetBlock);
			tdxBlockModify(cybzpjjTdxFileName_multi, chuangyebanSetBlock);
			tdxBlockModify(cybzpjjTdxFileName_hongta, chuangyebanSetBlock);
		}
	}

	/*
	//保存选股结果到文件
	codeResultSave(resultSet);

	//通达信板块修改
	string dateStr = dateStr;
	tdxBlockAdd(dateStr, resultSet);
	if (1 == fileIndex) // 只在最开始时增加block名称
	{
		tdxBlockCfgModify(dateStr);
	}
	*/
}

