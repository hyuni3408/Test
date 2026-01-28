#pragma once

static std::string to_str(int t)
{
	std::stringstream ss;
	ss << t;
	std::string str = ss.str();
	return str;
}

static std::string to_str(float t)
{
	std::stringstream ss;
	ss << t;
	std::string str = ss.str();
	return str;
}

static std::string to_str(long t)
{
	std::stringstream ss;
	ss << t;
	std::string str = ss.str();
	return str;
}

static std::string to_str(double t)
{
	std::stringstream ss;
	ss << t;
	std::string str = ss.str();
	return str;
}

static int from_str_to_int(std::string t)
{
	const char* buffer = t.c_str();
	int i = atoi(buffer);
	return i;
}

static long from_str_to_long(std::string t)
{
	const char* buffer = t.c_str();
	long i = atol(buffer);
	return i;
}

static double from_str_to_double(std::string t)
{
	const char* buffer = t.c_str();
	double i = atof(buffer);
	return i;
}

static float from_str_to_float(std::string t)
{
	const char* buffer = t.c_str();
	float i = (float)atof(buffer);
	return i;
}

static std::wstring from_str_to_wstr(const std::string& str)
{
	//std::string 을 std::wstring으로 변환
	int nLen = 0;
	int nstrLength = 0;

	nstrLength = static_cast<int>(str.length()) + 1;

	nLen = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), nstrLength, nullptr, 0);

	std::wstring wstr(nLen, L'0');
	MultiByteToWideChar(CP_UTF8, 0, str.c_str(), nstrLength, &wstr[0], nLen);

	return wstr;
}

static CString from_str_to_CString(const std::string& str)
{
	return CString(from_str_to_wstr(str).c_str());
}

static std::vector<std::string> from_str_split(std::string input, char delimiter)
{
	std::vector<std::string> answer;
	std::stringstream ss(input);
	std::string temp;

	while (getline(ss, temp, delimiter)) {
		answer.push_back(temp);
	}

	return answer;
};

static std::string from_str_remove_blank(std::string str)
{
	int nBlank = std::count(str.begin(), str.end(), ' ');

	std::remove(str.begin(), str.end(), ' ');

	return str.substr(0, str.length() - nBlank);
}