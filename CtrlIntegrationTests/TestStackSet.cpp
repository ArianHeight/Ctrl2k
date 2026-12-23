#include "pch.h"

static void genRandomTestSet(ahl::stack_set<MoveTester, 35>& base, ahl::stack_map<int, MoveTester::id_t, 35>& ids, int count)
{
    int rval = genRandInt();
    for(int i = 0; i < 35 && i < count; ++i)
    {
        MoveTester val = rval + i;
        ids.insert(val.val, val.get_id());
        base.insert(std::move(val));
    }
}


TEST(stack_set, construction)
{
    ahl::stack_set<MoveTester, 35> vbase;
    ahl::stack_map<int, MoveTester::id_t, 35> vId;
    genRandomTestSet(vbase, vId, 30);

    ahl::stack_set<MoveTester, 35> v1(vbase);
    EXPECT_EQ(v1, vbase);
    for(int i = 0; i < 30; ++i)
    {
        EXPECT_NE(v1.at_index(i).get_id(), vbase.at_index(i).get_id());
        EXPECT_EQ(vId[vbase.at_index(i).val], vbase.at_index(i).get_id());
    }

    ahl::stack_set<MoveTester, 35> v2(std::move(vbase));
    EXPECT_EQ(v1, v2);
    EXPECT_TRUE(vbase.empty());
    for(int i = 0; i < 30; ++i)
    {
        EXPECT_NE(v2.at_index(i).get_id(), v1.at_index(i).get_id());
        EXPECT_EQ(vId[v2.at_index(i).val], v2.at_index(i).get_id());
    }
}

TEST(stack_set, assignment)
{
    ahl::stack_set<MoveTester, 35> vbase;
    ahl::stack_map<int, MoveTester::id_t, 35> vId;
    genRandomTestSet(vbase, vId, 30);

    ahl::stack_set<MoveTester, 35> v1;
    v1.insert(30);
    v1 = vbase;
    EXPECT_EQ(v1, vbase);
    for(int i = 0; i < 30; ++i)
    {
        EXPECT_NE(v1.at_index(i).get_id(), vbase.at_index(i).get_id());
        EXPECT_EQ(vId[vbase.at_index(i).val], vbase.at_index(i).get_id());
    }

    ahl::stack_set<MoveTester, 35> v2;
    v2.insert(13);
    v2 = std::move(vbase);
    EXPECT_EQ(v1, v2);
    EXPECT_TRUE(vbase.empty());
    for(int i = 0; i < 30; ++i)
    {
        EXPECT_NE(v2.at_index(i).get_id(), v1.at_index(i).get_id());
        EXPECT_EQ(vId[v2.at_index(i).val], v2.at_index(i).get_id());
    }
}

TEST(stack_set, template_construction)
{
    ahl::stack_set<MoveTester, 35> vbase;
    ahl::stack_map<int, MoveTester::id_t, 35> vId;
    genRandomTestSet(vbase, vId, 30);

    ahl::stack_set<MoveTester, 30> v1(vbase);
    EXPECT_EQ(v1, vbase);
    for(int i = 0; i < 30; ++i)
    {
        EXPECT_NE(v1.at_index(i).get_id(), vbase.at_index(i).get_id());
        EXPECT_EQ(vId[vbase.at_index(i).val], vbase.at_index(i).get_id());
    }

    ahl::stack_set<MoveTester, 30> v2(std::move(vbase));
    EXPECT_EQ(v1, v2);
    EXPECT_TRUE(vbase.empty());
    for(int i = 0; i < 30; ++i)
    {
        EXPECT_NE(v2.at_index(i).get_id(), v1.at_index(i).get_id());
        EXPECT_EQ(vId[v2.at_index(i).val], v2.at_index(i).get_id());
    }
}

TEST(stack_set, template_assignment)
{
    ahl::stack_set<MoveTester, 35> vbase;
    ahl::stack_map<int, MoveTester::id_t, 35> vId;
    genRandomTestSet(vbase, vId, 30);

    ahl::stack_set<MoveTester, 30> v1;
    v1.insert(14);
    v1 = vbase;
    EXPECT_EQ(v1, vbase);
    for(int i = 0; i < 30; ++i)
    {
        EXPECT_NE(v1.at_index(i).get_id(), vbase.at_index(i).get_id());
        EXPECT_EQ(vId[vbase.at_index(i).val], vbase.at_index(i).get_id());
    }

    ahl::stack_set<MoveTester, 30> v2;
    v2.insert(15);
    v2 = std::move(vbase);
    EXPECT_EQ(v1, v2);
    EXPECT_TRUE(vbase.empty());
    for(int i = 0; i < 30; ++i)
    {
        EXPECT_NE(v2.at_index(i).get_id(), v1.at_index(i).get_id());
        EXPECT_EQ(vId[v2.at_index(i).val], v2.at_index(i).get_id());
    }
}

TEST(stack_set, failed_cstr_assign)
{
    ahl::stack_set<MoveTester, 35> vbase;
    ahl::stack_map<int, MoveTester::id_t, 35> vId;
    genRandomTestSet(vbase, vId, 30);

    auto vCopy = vbase;
    vbase = vbase;
    EXPECT_EQ(vCopy, vbase);
    for(size_t i = 0; i < vbase.size(); ++i)
    {
        EXPECT_EQ(vbase.at_index(i).get_id(), vId[vbase.at_index(i).val]);
    }
    vbase = std::move(vbase);
    EXPECT_EQ(vCopy, vbase);
    for(size_t i = 0; i < vbase.size(); ++i)
    {
        EXPECT_EQ(vbase.at_index(i).get_id(), vId[vbase.at_index(i).val]);
    }

    auto copy_construct = [](const ahl::stack_set<MoveTester, 35>& base)
    {
        ahl::stack_set<MoveTester, 8> v1(base);
    };

    auto copy_assign = [](const ahl::stack_set<MoveTester, 35>& base)
    {
        ahl::stack_set<MoveTester, 8> v1;
        v1.insert(35);
        v1 = base;
    };

    auto move_construct = [](ahl::stack_set<MoveTester, 35>&& base)
    {
        ahl::stack_set<MoveTester, 8> v2(std::move(base));
    };

    auto move_assign = [](ahl::stack_set<MoveTester, 35>&& base)
    {
        ahl::stack_set<MoveTester, 8> v2;
        v2.insert(17);
        v2 = std::move(base);
    };

    EXPECT_DEBUG_DEATH(copy_construct(vbase), ANY_ASSERT_REGEX);
    EXPECT_DEBUG_DEATH(copy_assign(vbase), ANY_ASSERT_REGEX);
    EXPECT_DEBUG_DEATH(move_construct(std::move(vbase)), ANY_ASSERT_REGEX);
    EXPECT_DEBUG_DEATH(move_assign(std::move(vbase)), ANY_ASSERT_REGEX);
}

TEST(stack_set, equals)
{
    ahl::stack_set<int, 35> vbase;
    for(int i = 0; i < 35; ++i)
    {
        vbase.insert(genRandInt());
    }

    ahl::stack_set<int, 35> v1 = vbase;
    int randIndex = genRandInt(0, 15);
    EXPECT_EQ(v1, vbase);
    int randVal = vbase.at_index(randIndex);
    v1.erase(randVal);
    v1.insert(randVal + 1);
    EXPECT_NE(v1, vbase);
}

TEST(stack_set, misc)
{
    ahl::stack_set<MoveTester, 35> vbase;
    ahl::stack_map<int, MoveTester::id_t, 35> vId;
    genRandomTestSet(vbase, vId, 30);

    EXPECT_EQ(vbase.size(), 30);
    EXPECT_FALSE(vbase.empty());
    auto v1 = vbase;
    vbase.clear();
    EXPECT_NE(v1, vbase);
    EXPECT_TRUE(vbase.empty());
    v1.clear();
    EXPECT_EQ(v1, vbase);
}

TEST(stack_set, insertion)
{
    ahl::stack_set<int, 35> v1;
    EXPECT_TRUE(v1.empty());
    EXPECT_EQ(v1.capacity(), 35);
    for(int i = 0; i < 30; ++i)
    {
        v1.insert(i);
        EXPECT_TRUE(v1.contains(i));
    }
    EXPECT_TRUE(!v1.empty());
    EXPECT_EQ(v1.size(), 30);

    ahl::stack_set<MoveTester, 35> v2;
    for(int i = 0; i < 30; ++i)
    {
        MoveTester newVal = i;
        MoveTester::id_t id = newVal.get_id();
        v2.insert(std::move(newVal));
        size_t index = v2.find_index(i);
        EXPECT_TRUE(index >= 0 && index < 30);
        EXPECT_EQ(v2.at_index(index).val, i);
        EXPECT_EQ(v2.at_index(index).get_id(), id);
        EXPECT_NE(newVal.get_id(), id);
    }

    ahl::stack_set<int, 4> v3;
    EXPECT_EQ(v3.capacity(), 4);
    for(int i = 0; i < 4; ++i)
    {
        v3.insert(i);
    }
    EXPECT_DEBUG_DEATH(v3.insert(4), ANY_ASSERT_REGEX);
}

TEST(stack_set, access_data)
{
    ahl::stack_set<int, 35> v1;
    for(int i = 0; i < 10; ++i)
    {
        v1.insert(i);
    }

    for(int i = 0; i < 10; ++i)
    {
        EXPECT_EQ(v1.at_index(i), i);
        EXPECT_TRUE(v1.contains(i));
    }
    for(int i = 10; i < 20; ++i)
    {
        EXPECT_FALSE(v1.contains(i));
    }
}

TEST(stack_set, erase)
{
    ahl::stack_set<int, 35> v1;
    for(int i = 0; i < 10; ++i)
    {
        v1.insert(i);
    }

    v1.erase(1);
    EXPECT_FALSE(v1.contains(1));
    v1.erase(9);
    EXPECT_FALSE(v1.contains(9));
    v1.erase(6);
    EXPECT_FALSE(v1.contains(6));
    EXPECT_TRUE(v1.contains(5));

    for(int i = 5; i < 20; ++i)
    {
        v1.insert(i);
    }
    for(int i = 5; i < 20; ++i)
    {
        EXPECT_TRUE(v1.contains(i));
    }
}
