#include "ini.h"
#include "test.h"


void test_impl(void)
{
  struct Ini *ini = ini_parse_string(NULL, NULL);

  assert_true(ini == NULL);
}


int main(void)
{
  test_run(test_impl);
}

