#include "str/str_ops.h"
#include <gtest/gtest.h>

TEST(StrOps, AllocationMakesIndependentCopy) {
    char src[] = "abc";
    char *copy = str_alloc(src);
    src[0] = 'z';
    EXPECT_STREQ(copy, "abc");
    str_delete(copy);
}

TEST(StrOps, DeleteClearsPointer) {
    char *s = str_alloc("abc");
    str_delete(s);
    EXPECT_EQ(s, nullptr);
    str_delete(s);
}

TEST(StrOps, Length) {
    EXPECT_EQ(str_len("a b"), 3u);
    EXPECT_EQ(str_len(""), 0u);
    EXPECT_EQ(str_len(nullptr), 0u);
}

TEST(StrOps, CopyIncludesTerminator) {
    char dst[] = "long";
    str_copy(dst, "a");
    EXPECT_STREQ(dst, "a");
}

TEST(StrOps, ReplaceAllMatches) {
    char s[] = "banana";
    str_replace_char(s, 'a', 'o');
    EXPECT_STREQ(s, "bonono");
}

TEST(StrOps, ReplaceMissing) {
    char s[] = "abc";
    str_replace_char(s, 'z', 'o');
    EXPECT_STREQ(s, "abc");
}

TEST(StrOps, RemoveAllMatches) {
    char s[] = "banana";
    EXPECT_EQ(str_remove_char(s, 'n'), 2u);
    EXPECT_STREQ(s, "baaa");
}

TEST(StrOps, RemoveEveryCharacter) {
    char s[] = "aaa";
    EXPECT_EQ(str_remove_char(s, 'a'), 3u);
    EXPECT_STREQ(s, "");
}

TEST(StrOps, RemoveMissingAndEmpty) {
    char s[] = "abc";
    char empty[] = "";
    EXPECT_EQ(str_remove_char(s, 'x'), 0u);
    EXPECT_STREQ(s, "abc");
    EXPECT_EQ(str_remove_char(empty, 'x'), 0u);
    EXPECT_EQ(str_remove_char(nullptr, 'x'), 0u);
}

TEST(StrOps, ReplaceInEmptyString) {
    char s[] = "";
    str_replace_char(s, 'a', 'b');
    EXPECT_STREQ(s, "");
}
