/**
 * 2026, My personal json parser named MyJSON
 * Author: Airton Ishimori
 */

#include <stdio.h>
#include <stdlib.h>

#include "myjson.h"

void test() 
{
    printf("\n--- BEGIN: TEST TOKENIZER AND PARSER ---\n");

    //const char *str = "{\"a\":\"b\", \"c\":[], \"d\":1, \"e\":2.4, \"f\":0.0e10}";
    //const char *str = "{\"a\":\"b\", \"c\":[]}";
    //const char *str = "{\"a\":0.0e12, \"b\":0.1E-56, \"c\":2.5e+4, \"d\":6e7}";
    //const char *str = "{\"a\":true, \"b\":false, \"c\":null}";
    //const char *str = "{\"a\":true, \"b\":{\"mykey\":\"myval\"}, \"c\":null}";
    //const char *str = "{\"a\":true}";
    //const char *str = "{\"a\":[true]}";
    //const char *str = "{\"a\":[{\"b\":\"c\"},{\"d\":true}, \"elem\"]}";
    //const char *str = "[\"a\",true]";
    //const char *str = "{\"a\":\"c\"}";
    //const char *str = "{\"a\":2}";
    //const char *str = "{\"a\":[{\"b\":\"c\"},{\"d\":true},\"elem\"]}";
    //const char *str = "{}";
    const char *str = "{\"a\":[{}]}";

    printf("%s\n", str);

    myjson_t *mj = myjson_create();
    myjson_parse(mj, str);
    myjson_print(mj);
    myjson_free_root(mj);

    printf("\n--- END: TEST TOKENIZER AND PARSER ---\n");
}

void test_object()
{
    printf("\n--- BEGIN: TEST OBJECT CREATION ---\n");

    myjson_t *mj = myjson_create_root();
    myjson_t *obj = myjson_create_obj(6);
    myjson_t *str_pair = myjson_create_pair_str(MJ_STR("a"), MJ_STR("\r"));
    myjson_t *int_pair = myjson_create_pair_int(MJ_STR("b"), 45);
    myjson_t *double_pair = myjson_create_pair_double(MJ_STR("c"), 32.5e-4);
    myjson_t *true_pair = myjson_create_pair_true(MJ_STR("d"));
    myjson_t *false_pair = myjson_create_pair_false(MJ_STR("f"));
    myjson_t *null_pair = myjson_create_pair_null(MJ_STR("g"));

    myjson_add_pair_to_obj(obj, str_pair);
    myjson_add_pair_to_obj(obj, int_pair);
    myjson_add_pair_to_obj(obj, double_pair);
    myjson_add_pair_to_obj(obj, true_pair);
    myjson_add_pair_to_obj(obj, false_pair);
    myjson_add_pair_to_obj(obj, null_pair);

    myjson_del_pair_from_obj(obj, MJ_STR("c"));
    myjson_update_str_pair_in_obj(obj, MJ_STR("a"), MJ_STR("test"));
    myjson_update_int_pair_in_obj(obj, MJ_STR("b"), 90);
    myjson_update_double_pair_in_obj(obj, MJ_STR("c"), -12.9);
    myjson_update_bool_pair_in_obj(obj, MJ_STR("f"), 1);

    myjson_add_obj_to_root(mj, obj);

    myjson_print(mj);

    myjson_free_root(mj);

    printf("\n--- END: TEST OBJECT CREATION ---\n");
}

void test_object2()
{
    printf("\n--- BEGIN: TEST OBJECT CREATION ---\n");

    myjson_t *mj = myjson_create_root();
    myjson_t *obj = myjson_create_obj(1);

    myjson_t *int_pair = myjson_create_pair_int(MJ_STR("b"), 45);

    myjson_add_pair_to_obj(obj, int_pair);

    myjson_add_obj_to_root(mj, obj);

    myjson_t *new_int_pair = myjson_create_pair_int(MJ_STR("b"), 234);
    myjson_update_pair_in_obj(obj, MJ_STR("b"), new_int_pair);

    myjson_print(mj);

    myjson_free_root(mj);

    printf("\n--- END: TEST OBJECT CREATION ---\n");
}

void test_object3()
{
    printf("\n--- BEGIN: TEST OBJECT CREATION ---\n");

    myjson_t *mj = myjson_create_root();

    myjson_t *arr = myjson_create_arr(2);
    myjson_append_str_to_arr(arr, MJ_STR("letter_a"));
    myjson_append_str_to_arr(arr, MJ_STR("letter_b"));

    myjson_t *obj = myjson_create_obj(2);
    myjson_t *int_pair = myjson_create_pair_int(MJ_STR("number"), 654);
    myjson_t *arr_pair = myjson_create_pair_arr(MJ_STR("array"), arr);

    myjson_add_pair_to_obj(obj, int_pair);
    myjson_add_pair_to_obj(obj, arr_pair);

    myjson_add_obj_to_root(mj, obj);

    myjson_print(mj);
    myjson_free_root(mj);

    printf("\n--- END: TEST OBJECT CREATION ---\n");
}

void test_array()
{
    printf("\n--- BEGIN: TEST ARRAY CREATION ---\n");

    myjson_t *mj = myjson_create_root();
    myjson_t *arr = myjson_create_arr(7);
    
    myjson_append_str_to_arr(arr, MJ_STR("name"));
    myjson_append_int_to_arr(arr, 23);
    myjson_append_double_to_arr(arr, -4.5e-3);
    myjson_append_true_to_arr(arr);
    myjson_append_false_to_arr(arr);
    myjson_append_null_to_arr(arr);

    myjson_t *obj = myjson_create_obj(1);
    myjson_t *str_pair = myjson_create_pair_str(MJ_STR("a"), MJ_STR("\r"));
    myjson_add_pair_to_obj(obj, str_pair);

    myjson_replace_arr_elem_w_int(arr, 0, 678);
    myjson_replace_arr_elem_w_double(arr, 1, 33.2e+2);
    myjson_replace_arr_elem_w_true(arr, 1);
    myjson_replace_arr_elem_w_false(arr, 1);
    myjson_replace_arr_elem_w_null(arr, 1);
    myjson_replace_arr_elem_w_str(arr, 0, MJ_STR("testing"));

    myjson_del_elem_from_arr(arr, 1);

    myjson_append_obj_to_arr(arr, obj);

    myjson_add_arr_to_root(mj, arr);

    myjson_print(mj);

    myjson_free_root(mj);

    printf("\n--- END: TEST ARRAY CREATION ---\n");
}

void test_get_item()
{
    printf("\n--- START: TEST GET ITEM ---\n");

    const char *str = "{\"a\":true, \"b\":{\"mykey\":\"myval\"}, \"c\":null}";

    myjson_t *mj = myjson_create();
    myjson_parse(mj, str);

    myjson_print(mj);
    printf("\n");

    const myjson_t *item = myjson_get_obj_pair(mj, MJ_STR("mykey"));
    printf("Ptr: %p\n", (void *)item);
    myjson_print(item);
    printf("\n");

    const myjson_t *item2 = myjson_get_obj_pair(mj, MJ_STR("c"));
    printf("Ptr: %p\n", (void *)item2);
    myjson_print(item2);
    printf("\n");

    myjson_free_root(mj);

    printf("\n--- END: TEST GET ITEM ---\n");
}

void test_get_item2()
{
    printf("\n--- START: TEST GET ITEM ---\n");

    const char *str = "{\"a\":\"b\", \"c\":[], \"d\":1, \"e\":2.4, \"f\":2.7e10}";

    myjson_t *mj = myjson_create();
    myjson_parse(mj, str);

    myjson_print(mj);
    printf("\n");

    const myjson_t *item = myjson_get_obj_pair(mj, MJ_STR("c"));
    printf("Ptr: %p\n", (void *)item);
    myjson_print(item);
    printf("\n");

    const myjson_t *item2 = myjson_get_obj_pair(mj, MJ_STR("e"));
    printf("Ptr: %p\n", (void *)item2);
    myjson_print(item2);
    printf("\n");

    myjson_free_root(mj);

    printf("\n--- END: TEST GET ITEM ---\n");
}

void test_get_arr_elem()
{
    printf("\n--- START: TEST GET ARRAY ELEM---\n");

    myjson_t *mj = myjson_create_root();
    myjson_t *arr = myjson_create_arr(7);
    
    myjson_append_str_to_arr(arr, MJ_STR("testing-array"));
    myjson_append_int_to_arr(arr, 9093);
    myjson_append_double_to_arr(arr, -86e-3);
    myjson_append_true_to_arr(arr);
    myjson_append_false_to_arr(arr);
    myjson_append_null_to_arr(arr);

    myjson_add_arr_to_root(mj, arr);

    myjson_print(mj);
    printf("\n");

    const myjson_t *elem = myjson_get_arr_elem(mj, 2);
    myjson_print(elem);
    printf("\n");

    myjson_free_root(mj);

    printf("\n--- END: TEST GET ARRAY ELEM---\n");
}

void test_get_value()
{
    printf("\n--- START: TEST GET VALUE ---\n");

    const char *str = "{\"a\":\"b\", \"c\":[], \"d\":1, \"e\":2.4, \"f\":-3.7e10, \"g\":true}";

    myjson_t *mj = myjson_create_root();
    myjson_parse(mj, str);

    const myjson_t *pair = myjson_get_obj_pair(mj, MJ_STR("a"));
    myjson_print(pair);
    printf("\n");

    const strval_t val = myjson_get_strval_from_pair(pair);
    printf("string len: %zu, string value: %.*s\n", val.len, (int) val.len, val.value);

    const myjson_t *int_pair = myjson_get_obj_pair(mj, MJ_STR("d"));
    myjson_print(int_pair);
    printf("\n");
    int num = myjson_get_int_from_pair(int_pair);
    printf("number value: %d\n", num);
    myjson_print(mj);
    printf("\n");

    const myjson_t *double_pair = myjson_get_obj_pair(mj, MJ_STR("e"));
    myjson_print(double_pair);
    printf("\n");
    double num_f = myjson_get_double_from_pair(double_pair);
    printf("number value: %lf\n", num_f);
    myjson_print(mj);
    printf("\n");

    const myjson_t *bool_pair = myjson_get_obj_pair(mj, MJ_STR("g"));
    myjson_print(bool_pair);
    printf("\n");
    int b = myjson_get_bool_from_pair(bool_pair);
    printf("bool value: %d\n", b);
    myjson_print(mj);
    printf("\n");


    myjson_free_root(mj);

    printf("\n--- END: TEST GET VALUE ---\n");
}

void test_get_array_from_pair()
{
    printf("\n--- START: TEST GET ARRAY ELEM---\n");

    const char *str = "{\"a\":[true]}";

    printf("%s\n", str);

    myjson_t *root = myjson_create();
    myjson_parse(root, str);

    const myjson_t *pair = myjson_get_obj_pair(root, MJ_STR("a"));
    const myjson_t *arr = myjson_get_arr_from_pair(pair);
    const myjson_t *elem = myjson_get_arr_elem(arr, 0);
    myjson_print(elem);

    printf("Number of elements in array: %zu", myjson_get_arr_len(arr));

    myjson_free_root(root);

    printf("\n--- END: TEST TOKENIZER AND PARSER ---\n");
}

void test_get_obj_from_pair()
{
    printf("\n--- START: TEST GET ARRAY ELEM---\n");

    //const char *str = "{\"a\":{\"b\":10, \"c\":20}}";
    const char *str = "{\"master\":{\"a\":5, \"b\":10, \"c\":20}}";
    //const char *str = "{\"R\":0,\"G\":0,\"B\":0}";

    printf("%s\n", str);

    myjson_t *root = myjson_create();
    myjson_parse(root, str);

    const myjson_t *pair = myjson_get_obj_pair(root, MJ_STR("master"));
    myjson_print(pair);
    printf("\n");

    const myjson_t *obj = myjson_get_obj_from_pair(pair);
    myjson_print(obj);
    printf("\n");

    pair = myjson_get_obj_pair(root, MJ_STR("a"));
    myjson_print(pair);
    printf("\n");

    myjson_free_root(root);

    printf("\n--- END: TEST TOKENIZER AND PARSER ---\n");
}

int main () 
{
 /*   test();
    printf("\n");

    test_object();
    printf("\n");

    test_object2();
    printf("\n");

    test_object3();
    printf("\n");

    test_array();
    printf("\n");

    test_get_item();
    printf("\n");

    test_get_item2();
    printf("\n");

    test_get_arr_elem();
    printf("\n");

    test_get_value();
    printf("\n");

    test_get_array_from_pair();
    printf("\n");
*/
    test_get_obj_from_pair();
    printf("\n");

    printf("myjson lib\n");

    return 0;
}
