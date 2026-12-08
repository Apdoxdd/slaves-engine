
#pragma once

#include "slave.hpp"
#include <curl/curl.h>
#include <libxml/HTMLparser.h>
#include <libxml/xpath.h>
#include <libxml/uri.h>
#include <condition_variable>
#include <mutex>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>
#include <set>
#include <atomic>
#include <algorithm>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <map>

 //bool normalize_link(const CURLU *base, std::string href, std::string& out);
namespace utlis 
{

	inline std::atomic<unsigned int> crawl_count {0};
	//NEW
		struct stats_t
	{
		std::mutex mtx;
		unsigned long fail_timeout {0};
		unsigned long fail_http {0};
		unsigned long fail_other {0};
		std::map<int, unsigned long> fail_codes;
		std::map<long, unsigned long> http_status;
		std::unordered_map<std::string, unsigned long> http_host;
		double parse_seconds {0};
		double download_seconds {0};
		unsigned long parsed_pages {0};
	};
	inline stats_t stats;
	//NEW
	struct sheep 
	{
		std::string doc;
		std::string url;
		CURL *es_handle;
		bool active;
	};
	constexpr int MAX_SHEEP = 300;
	constexpr int LOCAL_Q_SIZE = 1000;

	inline std::atomic<unsigned int> count {0};
	void setup_multihandle(CURLM *&shephard_handle, std::unordered_map<CURL *, sheep>& sheep_map);
	void setup_easyhandle(CURL *&handle, std::string& response);
	bool do_request(CURL* handle, std::string& base_url, std::string& response);
	void extract_links(std::string& base_url, std::string& response, std::set<std::string>& links);
	//NEW
	void print_report(double mins, int batches);
	//NEW
	void slave_work(CURLM *&shephard_handle,
		std::queue<std::string>&,
		std::mutex&,
		std::vector<html_urls>&,
		std::mutex&,
		std::vector<std::string>&,
		std::mutex&,
		std::condition_variable&);
}
