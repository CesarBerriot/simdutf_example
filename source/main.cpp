#include <iostream>
#include <memory>
#include <sstream>
#include <simdutf.h>

typedef std::pair<std::string, std::string> data_t;

static void log_data(std::string label, data_t);
static std::string encode(data_t);
static data_t decode(std::string);

int main()
{	data_t initial_data =
		{	"The quick brown fox jumps over the lazy dog.",
			"!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~"
		};
	log_data("initial", initial_data);

	std::string encoded_data = encode(initial_data);
	std::cout << "encoded data :\n" << encoded_data << std::endl;

	data_t decoded_data = decode(encoded_data);
	log_data("decoded", decoded_data);

	return EXIT_SUCCESS;
}

static void log_data(std::string label, data_t data)
{	auto data_line =
		[](std::string data)
		{	return (std::stringstream() << "  - " << data << '\n').str();
		};
	std::cout <<
		label << " data :\n" <<
		data_line(data.first) <<
		data_line(data.second);
}

static std::string encode(data_t initial_data)
{	auto & [ data1, data2 ] = initial_data;
	int input_size = data1.length() + data2.length() + 2;
	auto input = std::make_unique<char[]>(input_size);
	input[data1.length()] = '\0';
	input[data1.length() + 1 + data2.length()] = '\0';
	memcpy(input.get(), data1.data(), data1.length());
	memcpy(input.get() + data1.length() + 1, data2.data(), data2.length());
	int output_length = simdutf::base64_length_from_binary(input_size);
	auto output = std::make_unique<char[]>(output_length + 1);
	output[output_length] = '\0';
	int written_bytes =  simdutf::binary_to_base64(input.get(), input_size, output.get());
	if(written_bytes != output_length)
		abort();
	return std::string(output.get(), output_length);
}

static data_t decode(std::string encoded_data)
{	int output_size = simdutf::maximal_binary_length_from_base64(encoded_data.data(), encoded_data.length());
	auto output = std::make_unique<char[]>(output_size);
	simdutf::result decode_result = simdutf::base64_to_binary(encoded_data.data(), encoded_data.length(), output.get());
	if(decode_result.error != simdutf::error_code::SUCCESS)
		abort();
	data_t result;
	result.first = output.get();
	result.second = output.get() + result.first.length() + 1;
	return result;
}
