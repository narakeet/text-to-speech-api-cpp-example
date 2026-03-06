#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <curl/curl.h>

static size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp) {
	std::string *response = static_cast<std::string *>(userp);
	size_t total = size * nmemb;
	response->append(static_cast<char *>(contents), total);
	return total;
}

int text_to_speech(const std::string &api_key, const std::string &voice, const std::string &text, const std::string &output_path) {
	CURL *curl = curl_easy_init();
	if (!curl) {
		std::cerr << "Error: failed to initialize curl" << std::endl;
		return 1;
	}

	std::string url = "https://api.narakeet.com/text-to-speech/mp3?voice=" + voice;
	std::string response_body;

	struct curl_slist *headers = NULL;
	headers = curl_slist_append(headers, "Accept: application/octet-stream");
	headers = curl_slist_append(headers, "Content-Type: text/plain");
	headers = curl_slist_append(headers, ("x-api-key: " + api_key).c_str());

	curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
	curl_easy_setopt(curl, CURLOPT_POST, 1L);
	curl_easy_setopt(curl, CURLOPT_POSTFIELDS, text.c_str());
	curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, static_cast<long>(text.size()));
	curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
	curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
	curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_body);
	curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);

	CURLcode res = curl_easy_perform(curl);

	if (res != CURLE_OK) {
		std::cerr << "Error: " << curl_easy_strerror(res) << std::endl;
		curl_slist_free_all(headers);
		curl_easy_cleanup(curl);
		return 1;
	}

	long http_code = 0;
	curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);

	curl_slist_free_all(headers);
	curl_easy_cleanup(curl);

	if (http_code != 200) {
		std::cerr << "API error " << http_code << ": " << response_body << std::endl;
		return 1;
	}

	std::ofstream file(output_path, std::ios::binary);
	if (!file.is_open()) {
		std::cerr << "Error: could not create file " << output_path << std::endl;
		return 1;
	}

	file.write(response_body.data(), response_body.size());
	file.close();

	return 0;
}

int main() {
	const char *env_key = std::getenv("NARAKEET_API_KEY");
	if (!env_key || std::string(env_key).empty()) {
		std::cerr << "Please set NARAKEET_API_KEY environment variable" << std::endl;
		return 1;
	}

	std::string api_key(env_key);

	int result = text_to_speech(api_key, "emma", "Hi there from C++", "output.mp3");
	if (result != 0) {
		return 1;
	}

	std::cout << "File saved at: output.mp3" << std::endl;
	return 0;
}
