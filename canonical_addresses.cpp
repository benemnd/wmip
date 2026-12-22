/**
* Ch. 5 of What Makes It Page? - "Paging"
* Small project where I check whether an address is canonical or not
* If it is, I get its page table indices.
*/

#include <iostream>
#include <algorithm> /** std::all_of */
#include <string> /** std::string, std::string_view */

#include <inttypes.h> /** PRIu64, PRIx64 macro */
#include <optional> /** for invalid input */

/** @todo: compute the length of the string at compile-time */

constexpr size_t str_length(std::string_view str) { return str.size(); }

std::optional<std::uint64_t> get_address(std::string address) {
	
	/** Check whether the address is exactly 16 digits and hexadecimal */
	if (str_length(address) != 16)
		return std::nullopt;

	if (!(std::all_of(address.begin(), address.end(), ::isxdigit)))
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

	printf("0x%" PRIX64 "'s table indices [PML4, PDPT, PD, PT, offset]: \n", address);

	auto pml4 = extract_bits(address, 39, 0x1FF);
	auto pdpt = extract_bits(address, 30, 0x1FF);
	auto pd = extract_bits(address, 21, 0x1FF);
	auto pt = extract_bits(address, 12, 0x1FF);
	auto offset = extract_bits(address, 0, 0xFFF);

	printf("PML4: %" PRIu64 "\n", pml4);
	printf("PDPT: %" PRIu64 "\n", pdpt);
	printf("PD: %" PRIu64 "\n", pd);
	printf("PT: %" PRIu64 "\n", pt);
	printf("Offset: %" PRIu64 "\n", offset);
}

int main() {

	auto address = get_address("FFFF800012345678");

	if (is_canonical(address.value()) == true)
		get_table_indices(address.value());
	else
		printf("0x%" PRIX64 " is not canonical\n", address.value());
	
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
