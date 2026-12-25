/**
* Ch. 5 of What Makes It Page? - "Paging"
* Small project where I check whether an address is canonical or not
* If it is, I get its page table indices.
* 
* 25/12/2026 Improved code after getting some feedback
*/

#include <iostream>
#include <algorithm> /** std::all_of */
#include <string> /** std::string, std::string_view */
#include <optional> /** for invalid input */

std::optional<std::uint64_t> get_address(std::string address) {
	
	/** Check whether the address is exactly 16 digits and hexadecimal */
	if (address.size() != 16)
		return std::nullopt;

	if (!(std::all_of(address.begin(), address.end(), [](unsigned char c) { return ::isxdigit(c); })))
		return std::nullopt;

	/** Convert the string to a base-16 integer */
	std::uint64_t result = std::stoull(address, nullptr, 16);

	return result;
}

/**
* grab bits 47 through 63
* and check whether all of those specific bits are set or not
*/
bool is_canonical(std::uint64_t address) {

	std::uint64_t bits47_63 = address >> 47;
	bool canonical = (bits47_63 == 0) || (bits47_63 == 0x1FFFF);

	return canonical;
}

/** helper function that extracts bits */
std::uint64_t extract_bits(std::uint64_t start_address, int shift, std::uint64_t bitmask) {
	return (start_address >> shift) & bitmask;
}

/**
* WMIP:
* every page table level has 512 (2^9) entries, so every table index is 9 bits wide
* So dropping down one level toward the offset means the shift amount drops by 9
* 9-bit mask = 0x1FF, 12-bit mask = 0xFFF
*/
void get_table_indices(std::uint64_t address) {

	printf("0x%llX's table indices [PML4, PDPT, PD, PT, offset]: \n", address);

	auto pml4 = extract_bits(address, 39, 0x1FF);
	auto pdpt = extract_bits(address, 30, 0x1FF);
	auto pd = extract_bits(address, 21, 0x1FF);
	auto pt = extract_bits(address, 12, 0x1FF);
	auto offset = extract_bits(address, 0, 0xFFF);

	printf("PML4: %llu\n", pml4);
	printf("PDPT: %llu\n", pdpt);
	printf("PD: %llu\n", pd);
	printf("PT: %llu\n", pt);
	printf("Offset: %llu\n", offset);
}

int main() {

	try {

		auto address_maybe = get_address("FFFF800012345678");

		if (!address_maybe)
			throw std::runtime_error("Bad address - it is not 16 digits long nor hexadecimal, or both.");

		std::uint64_t address = *address_maybe;

		if (is_canonical(address))
			get_table_indices(address);
		else
			printf("0x%llX is not canonical\n", address);
	}
	catch (const std::exception& ex) {

		std::cerr << ex.what() << '\n';
		return -1;
	}

	return 0;
}

//0xFFFF800012345678 = canonical : yes, PML4 = 256, PDPT = 0, PD = 145, PT = 325, offset = 1656
//0x00007FFFFFFFFFFF = canonical : yes, PML4 = 255, PDPT = 511, PD = 511, PT = 511, offset = 4095
//0x0000800000000000 = canonical : no

/**
* Bit ranges
* 63:48  unused
* 47:39  PML4 index(9 bits)
* 38:30  PDPT index(9 bits)
* 29:21  PD index(9 bits)
* 20:12  PT index(9 bits)
* 11:0   offset(12 bits)
*/
