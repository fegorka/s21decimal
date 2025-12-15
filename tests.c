#include "tests.h"
#include "check.h"

int main(void) {
    SRunner *sr = srunner_create(decimal_to_int_s());
    //srunner_add_suite(sr, int_to_decimal_s());
   // srunner_add_suite(sr, decimal_to_float_s());
   // srunner_add_suite(sr, decimal_to_int_s());

    srunner_run_all(sr, CK_NORMAL);
    int number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);
    return (number_failed == 0) ? 0 : 1; 
}
