#include "ini.h"
#include "test.h"
#include <stdlib.h>


void test_impl(void)
{
  assert_true(ini_parse_string("[]\nk=v", NULL) == NULL);
  assert_true(ini_parse_string("[ ]\nk=v", NULL) == NULL);

  struct Ini *ini = ini_parse_string(
    "k = hello   ; comment\n"
    "tab = hello\t; comment\n"
    "semi = foo\\;bar\n"
    "ke\\;y = value\n"
    "nl = hello\\n ; comment\n"
    "[ section ]\n"
    "a=1",
    NULL);

  assert_true(ini != NULL);
  assert_num_equal(ini->count, 2);

  struct IniSection *section = ini->sections[0];
  assert_string_equal(section->name, "");
  assert_num_equal(section->count, 5);
  assert_string_equal(section->key_value_pairs[0]->key, "k");
  assert_string_equal(section->key_value_pairs[0]->value, "hello");
  assert_string_equal(section->key_value_pairs[1]->value, "hello");
  assert_string_equal(section->key_value_pairs[2]->value, "foo;bar");
  assert_string_equal(section->key_value_pairs[3]->key, "ke;y");
  assert_string_equal(section->key_value_pairs[4]->value, "hello\n");

  section = ini->sections[1];
  assert_string_equal(section->name, "section");
  assert_num_equal(section->count, 1);
  assert_string_equal(section->key_value_pairs[0]->value, "1");

  char *ini_text = ini_to_string(ini);
  assert_true(ini_text != NULL);
  assert_string_equal(ini_text,
    "k=hello\n"
    "tab=hello\n"
    "semi=foo\\;bar\n"
    "ke\\;y=value\n"
    "nl=hello\\n\n"
    "\n"
    "[section]\n"
    "a=1\n"
    "\n");

  struct Ini *reparsed = ini_parse_string(ini_text, NULL);
  assert_true(reparsed != NULL);
  assert_num_equal(reparsed->count, 2);
  assert_string_equal(reparsed->sections[0]->key_value_pairs[2]->value, "foo;bar");
  assert_string_equal(reparsed->sections[0]->key_value_pairs[3]->key, "ke;y");
  assert_string_equal(reparsed->sections[0]->key_value_pairs[4]->value, "hello\n");

  ini_release_ini_structure(reparsed);
  free(ini_text);
  ini_release_ini_structure(ini);
}

int main(void)
{
  test_run(test_impl);
}
