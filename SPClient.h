#pragma once
#include <string>
#include <mutex>
#include <optional>
#include <unordered_map>
#include <vector>

#ifdef  _WIN32
#ifdef SP_CLIENT_LPC
	#ifdef _WIN64
		#pragma comment(lib, "SpaaSqaLpcClientNim64.lib")
	#else
		#pragma comment(lib, "SpaaSqaLpcClientNim.lib")
	#endif
	#if defined(SP_CLIENT_SPC) || defined(SP_CLIENT_XPC)
		#error "Only one of 3 SP macros must be defined SP_CLIENT_LPC, SP_CLIENT_SPC or SP_CLIENT_XPC"
	#endif
#endif
#ifdef SP_CLIENT_SPC
	#ifdef _WIN64
		#pragma comment(lib, "SpaaSqaSpcClientNim64.lib")
	#else
		#pragma comment(lib, "SpaaSqaSpcClientNim.lib")
	#endif
	#if defined(SP_CLIENT_XPC)
		#error "Only one of 3 SP macros must be defined SP_CLIENT_LPC, SP_CLIENT_SPC or SP_CLIENT_XPC"
	#endif
#endif
#ifdef SP_CLIENT_XPC
	#ifdef _WIN64
		#pragma comment(lib, "SpaaSqaXpcClientNim64.lib")
	#else
		#pragma comment(lib, "SpaaSqaXpcClientNim.lib")
	#endif
#endif
#endif
#if !defined(SP_CLIENT_SPC) && !defined(SP_CLIENT_XPC) && !defined(SP_CLIENT_LPC)
	#error "One of 3 SP macros must be defined SP_CLIENT_LPC (SpaaSqaLpcClientNim), SP_CLIENT_SPC (SpaaSqaSpcClientNim), or SP_CLIENT_XPC (SpaaSqaXpcClientNim)"
#endif

namespace sp {

	class caAddressRequest
	{
	public:
		std::string options;

		std::string recipient;
		std::string address_line;
		std::string city;
		std::string province;
		std::string postal_code;
	};


	class caParseResponse
	{
	public:
		std::string address_type;
		std::string address_type_desc;
		std::string recipient;
		std::string address_line;
		std::string street_number;
		std::string street_suffix;
		std::string street_name;
		std::string street_type;
		std::string street_direction;
		std::string unit_type;
		std::string unit_number;
		std::string service_type;
		std::string service_number;
		std::string service_area_name;
		std::string service_area_type;
		std::string service_area_qualifier;
		std::string city;
		std::string city_abbrev_long;
		std::string city_abbrev_short;
		std::string province;
		std::string postal_code;
		std::string country;
		std::string cpct_information;
		std::string extra_information;
		std::string unidentified_component;

		/// <summary>
		/// Valid Address
		/// * P = Parsed &amp; Valid
		/// 
		/// Invalid Address
		/// * I = Parsed &amp; Invalid
		/// </summary>

		std::string status_flag;
		std::string status_messages;

		std::vector<std::string> function_messages;
		int ret;

		bool ok() {
			return ret == 0 && status_flag == "V";
		}
	};

	class caCorrectionResponse
	{
	public:
		caCorrectionResponse() {
			ret = -1;
		}

		std::string recipient;
		std::string address_line;
		std::string city;
		std::string province;
		std::string postal_code;
		std::string extra_information;
		std::string unidentified_component;

		/// <summary>
		/// * V = Submitted address is Valid
		/// * C = Submitted address is Corrected
		/// * N = Submitted address is Not correct
		/// * F = Submitted address is Foreign
		/// </summary>

		std::string status_flag;
		std::string status_messages;

		int ret;
		std::vector<std::string> function_messages;

		bool ok() {
			return ret == 0 && status_flag.find_first_of("VC") != std::string::npos;
		}
	};

	class ConnectionResponse
	{
	public:
		ConnectionResponse() {
			ret = -1;
		}
		std::string status_flag;
		std::string status_messages;
		int ret;
		bool ok() {
			return ret == 0 && status_flag == "N";
		}
	};



	class Options
	{
	public:
		std::optional<int> MaximumTryMessages;
		std::optional<int> ErrorTolerance;

		std::optional<bool> PrintInformationMessages;
		std::optional<bool> PrintChangeMessages;
		std::optional<bool> PrintErrorMessages;
		std::optional<bool> PrintTryMessages;
		std::optional<bool> PrintOptimizeMessages;

		std::string PreferredLanguageStyle;
		std::string UserLanguage;
		std::string PrintMessageNumbers;
		std::string PreferredUnitDesignatorKeyword;
		std::string PreferredUnitDesignatorStyle;
		std::string OutputFormatGuide;
		std::string ExceptionReportLevel;
		std::string OptimizeAddress;
	};


	class caFetchAddressRequest
	{
	public:
		std::string options;
		int street_number;
		std::string unit_number;
		std::string postal_code;
	};

	class caFetchAddressResponse
	{
	public:
		std::string address_line;
		std::string city;
		std::string province;
		std::string postal_code;
		std::string country;
		std::string status_flag;
		std::string status_messages;
		int ret;
		bool ok() {
			return ret == 0 && status_flag == "N";
		}
	};

	class GetInfoResponse
	{
		std::unordered_map<std::string, std::string> info;
		std::string status_flag;
		std::string status_messages;
		int ret;
		bool ok() {
			return ret == 0 && status_flag == "N";
		}
	};


	class caFormatAddressRequest
	{
	public:
		std::string options;
		std::string address_line;
		std::string city;
		std::string province;
		std::string postal_code;
		std::string country;
	};

	class caFormatAddressResponse
	{
	public:

		std::string format_line_one;
		std::string format_line_two;
		std::string format_line_three;
		std::string format_line_four;
		std::string format_line_five;
		std::string status_flag;
		std::string status_messages;
		int ret;
		bool ok() {
			return ret == 0 && status_flag == "N";
		}
	};


	class caValidateAddressRequest
	{
	public:
		std::string options;
		std::string address_line;
		std::string city;
		std::string province;
		std::string postal_code;
		std::string country;
	};

	class caValidateAddressResponse
	{
	public:
		std::string status_flag;
		std::string status_messages;
		std::vector<std::string> function_messages;
		int ret;
		bool ok() {
			return ret == 0 && status_flag == "N";
		}
	};

	class StreetPerfectNativeClient
	{
	public:
		static ConnectionResponse Connect(const char* constr);
		static ConnectionResponse Disconnect();
		static caCorrectionResponse caCorrectAddress(caAddressRequest& req);
		static caParseResponse caParseAddress(caAddressRequest& req);
		static caFetchAddressResponse caFetchAddress(caFetchAddressRequest& req);
		static caFormatAddressResponse caFormatAddress(caFormatAddressRequest& req);

	private:
		static std::mutex _mtx;
		static std::vector<std::string> splitCRLF(const char* buf);
	};

}