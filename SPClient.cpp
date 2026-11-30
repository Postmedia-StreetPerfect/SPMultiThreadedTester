#include <mutex>
#include <string>
#include <string_view>
#include <vector>

#include "CStringOut.h"
#include "StreetPerfectInterface.h"
#include "SPClient.h"

namespace sp {

	std::mutex StreetPerfectNativeClient::_mtx;

	// thread guard - not needed for XPC
#ifndef SP_CLIENT_XPC
	#define SP_LIB_MUTEX std::lock_guard<std::mutex> lock(_mtx);
#else
	#define SP_LIB_MUTEX ;
#endif

	char GS_XXX_out_null_string_15[100 + 1] = { "" };
	char GS_XXX_out_null_string_16[100 + 1] = { "" };
	char GS_XXX_out_null_string_17[100 + 1] = { "" };
	char GS_XXX_out_null_string_18[100 + 1] = { "" };
	char GS_XXX_out_null_string_19[100 + 1] = { "" };
	char GS_XXX_out_null_string_20[100 + 1] = { "" };
	char GS_XXX_out_null_string_21[100 + 1] = { "" };
	char GS_XXX_out_null_string_22[100 + 1] = { "" };
	char GS_XXX_out_null_string_23[100 + 1] = { "" };
	char GS_XXX_out_null_string_24[100 + 1] = { "" };
	char GS_XXX_out_null_string_25[100 + 1] = { "" };
	char GS_XXX_out_null_string_26[100 + 1] = { "" };

	//	std::mutex mtx;
	ConnectionResponse StreetPerfectNativeClient::Connect(const char* constr)
	{
		SP_LIB_MUTEX
		ConnectionResponse r;
#ifndef SP_CLIENT_XPC
		CStringOut status_flag_out(100);
		CStringOut status_messages_out(132);
		CStringOut in_parameter_file(2048, constr == nullptr ? "StreetPerfectAddressAccuracy.Ini" : constr);

		int ret = (int)StreetPerfectConnect(in_parameter_file, status_flag_out, status_messages_out);
		r.ret = ret;
		r.status_flag = status_flag_out.str();
		r.status_messages = status_messages_out.str();
#else
		r.status_flag = "X";
		r.status_messages = "StreetPerfectConnect() not available in this library";
#endif
		return r;
	}

	ConnectionResponse StreetPerfectNativeClient::Disconnect()
	{
		SP_LIB_MUTEX
		ConnectionResponse r;
#ifndef SP_CLIENT_XPC
		CStringOut status_flag_out(100);
		CStringOut status_messages_out(132);
		CStringOut in_parameter_file(2048, "");

		int ret = (int)StreetPerfectDisconnect(in_parameter_file, status_flag_out, status_messages_out);

		r.ret = ret;
		r.status_flag = status_flag_out.str();
		r.status_messages = status_messages_out.str();
#else
		r.status_flag = "X";
		r.status_messages = "StreetPerfectDisconnect() not available in this library";
#endif
		return r;
	}

	caCorrectionResponse StreetPerfectNativeClient::caCorrectAddress(caAddressRequest& req)
	{

		//CStringOut CAN_in_function(2048, "CAN_AddressCorrection");
		std::string CAN_in_function("CAN_AddressCorrection");
		CStringOut CAN_in_reserved(100, "");

		CStringOut CAN_out_status_flag(100);
		CStringOut CAN_out_recipient(100);
		CStringOut CAN_out_reserved(100);
		CStringOut CAN_out_address_line(200);
		CStringOut CAN_out_city(100);
		CStringOut CAN_out_province(100);
		CStringOut CAN_out_postal_code(100);
		CStringOut CAN_out_extra_information(200);
		CStringOut CAN_out_unidentified_component(100);

		CStringOut CAN_out_status_messages(300);
		CStringOut CAN_out_function_messages(3000);

		SP_LIB_MUTEX

		int ret = (int)StreetPerfectProcessAddress(req.options.data(),
			CAN_in_function.data(),
			req.recipient.data(),
			CAN_in_reserved,
			req.address_line.data(),
			req.city.data(),
			req.province.data(),
			req.postal_code.data(),
			CAN_out_status_flag,
			CAN_out_status_messages,
			CAN_out_function_messages,
			CAN_out_recipient,
			CAN_out_reserved,
			CAN_out_address_line,
			CAN_out_city,
			CAN_out_province,
			CAN_out_postal_code,
			CAN_out_extra_information,
			CAN_out_unidentified_component,
			GS_XXX_out_null_string_20,
			GS_XXX_out_null_string_21,
			GS_XXX_out_null_string_22,
			GS_XXX_out_null_string_23,
			GS_XXX_out_null_string_24,
			GS_XXX_out_null_string_25,
			GS_XXX_out_null_string_26
		);

		caCorrectionResponse r;
		r.ret = ret;

		r.status_flag = CAN_out_status_flag.str();
		r.status_messages = CAN_out_status_messages.str();

		r.address_line = CAN_out_address_line.str();
		r.city = CAN_out_city.str();
		r.postal_code = CAN_out_postal_code.str();
		r.province = CAN_out_province.str();

		r.extra_information = CAN_out_extra_information.str();
		r.unidentified_component = CAN_out_unidentified_component.str();

		r.function_messages = splitCRLF(CAN_out_function_messages.cstr());

		return r;
	}



	caParseResponse StreetPerfectNativeClient::caParseAddress(caAddressRequest& req)
	{

		CStringOut CAN_in_function(2048, "CAN_AddressParse");
		CStringOut CAN_in_reserved(100, "");

		CStringOut CAN_out_address_type(100);
		CStringOut CAN_out_street_number(100);
		CStringOut CAN_out_street_suffix(100);
		CStringOut CAN_out_street_name(100);
		CStringOut CAN_out_street_type(100);
		CStringOut CAN_out_street_direction(100);
		CStringOut CAN_out_unit_type(100);
		CStringOut CAN_out_unit_number(100);
		CStringOut CAN_out_service_type(100);
		CStringOut CAN_out_service_number(100);
		CStringOut CAN_out_service_area_name(100);
		CStringOut CAN_out_service_area_type(100);
		CStringOut CAN_out_service_area_qualifier(100);
		CStringOut CAN_out_extra_information(200);
		CStringOut CAN_out_unidentified_component(100);

		CStringOut CAN_out_status_flag(100);
		CStringOut CAN_out_status_messages(300);
		CStringOut CAN_out_function_messages(3000);

		SP_LIB_MUTEX

		int ret = (int)StreetPerfectProcessAddress(req.options.data(),
			CAN_in_function,
			req.recipient.data(),
			CAN_in_reserved,
			req.address_line.data(),
			req.city.data(),
			req.province.data(),
			req.postal_code.data(),
			CAN_out_status_flag,
			CAN_out_status_messages,
			CAN_out_function_messages,

			CAN_out_address_type,
			CAN_out_street_number,
			CAN_out_street_suffix,
			CAN_out_street_name,
			CAN_out_street_type,
			CAN_out_street_direction,
			CAN_out_unit_type,
			CAN_out_unit_number,
			CAN_out_service_type,
			CAN_out_service_number,
			CAN_out_service_area_name,
			CAN_out_service_area_type,
			CAN_out_service_area_qualifier,
			CAN_out_extra_information,
			CAN_out_unidentified_component
		);

		caParseResponse r;
		r.ret = ret;
		r.status_flag = CAN_out_status_flag.str();
		r.status_messages = CAN_out_status_messages.str();

		r.address_type = CAN_out_address_type.str();
		//	r.address_type_desc = addr_type_desc,
		r.street_number = CAN_out_street_number.str();
		r.street_suffix = CAN_out_street_suffix.str();
		r.street_name = CAN_out_street_name.str();
		r.street_type = CAN_out_street_type.str();
		r.street_direction = CAN_out_street_direction.str();
		r.unit_type = CAN_out_unit_type.str();
		r.unit_number = CAN_out_unit_number.str();
		r.service_type = CAN_out_service_type.str();
		r.service_number = CAN_out_service_number.str();
		r.service_area_name = CAN_out_service_area_name.str();
		r.service_area_type = CAN_out_service_area_type.str();
		r.service_area_qualifier = CAN_out_service_area_qualifier.str();


		r.extra_information = CAN_out_extra_information.str();
		r.unidentified_component = CAN_out_unidentified_component.str();

		r.function_messages = splitCRLF(CAN_out_function_messages.cstr());

		return r;
	}


	caFetchAddressResponse StreetPerfectNativeClient::caFetchAddress(caFetchAddressRequest& req)
	{

		CStringOut CAN_out_address_line(200);
		CStringOut CAN_out_city(200);
		CStringOut CAN_out_province(200);
		CStringOut CAN_out_postal_code(200);
		CStringOut CAN_out_country(200);
		CStringOut ARG_out_status_flag(200);
		CStringOut ARG_out_status_messages(200);

		caFetchAddressResponse r;
		r.ret = (int)StreetPerfectFetchAddress(req.options.data(),
			std::to_string(req.street_number).data(), 
			req.unit_number.data(),
			req.postal_code.data(),
			CAN_out_address_line,
			CAN_out_city, 
			CAN_out_province,
			CAN_out_postal_code, 
			CAN_out_country,
			ARG_out_status_flag,
			ARG_out_status_messages
		);

		r.address_line = CAN_out_address_line.str();
		r.city = CAN_out_city.str();
		r.province = CAN_out_province.str();
		r.postal_code = CAN_out_postal_code.str();
		//country = CAN_out_country.str();
		r.status_flag = ARG_out_status_flag.str();
		r.status_messages = ARG_out_status_messages.str();

		return r;
	}


	caFormatAddressResponse StreetPerfectNativeClient::caFormatAddress(caFormatAddressRequest& req)
	{
		CStringOut PS_CAN_out_format_line_one(300);
		CStringOut PS_CAN_out_format_line_two(300);
		CStringOut PS_CAN_out_format_line_three(300);
		CStringOut PS_CAN_out_format_line_four(300);
		CStringOut PS_CAN_out_format_line_five(300);
		CStringOut PS_ARG_out_status_flag(20);
		CStringOut PS_ARG_out_status_messages(300);
		char _in_not_used[100 + 1] = { "" };
		CStringOut _out_not_used(10);

		caFormatAddressResponse  r;
		r.ret = (int)StreetPerfectFormatAddress(req.options.data(),
			req.address_line.data(),
			req.city.data(),
			req.province.data(),
			req.postal_code.data(),
			_in_not_used,

			PS_CAN_out_format_line_one,
			PS_CAN_out_format_line_two,
			PS_CAN_out_format_line_three,
			PS_CAN_out_format_line_four,
			PS_CAN_out_format_line_five,
			PS_ARG_out_status_flag,
			PS_ARG_out_status_messages
		);

		r.format_line_one = PS_CAN_out_format_line_one.str();
		r.format_line_two = PS_CAN_out_format_line_two.str();
		r.format_line_three = PS_CAN_out_format_line_three.str();
		r.format_line_four = PS_CAN_out_format_line_four.str();
		r.format_line_five = PS_CAN_out_format_line_five.str();
		r.status_flag = PS_ARG_out_status_flag.str();
		r.status_messages = PS_ARG_out_status_messages.str();
		return r;
	}


	// helper
	std::vector<std::string> StreetPerfectNativeClient::splitCRLF(const char* buf)
	{
		std::vector<std::string> columns;
		std::string line(buf);
		char delimiter = ',';
		size_t start = 0;
		size_t end = line.find(delimiter);

		while (end != std::string::npos) {
			columns.push_back(line.substr(start, end - start));
			start = end + 1;
			end = line.find(delimiter, start);
		}

		// Add the final token (handles trailing commas by pushing an empty string)
		columns.push_back(line.substr(start));

		return columns;
	}
}