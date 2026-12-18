#include "ThorSerialize/BsonThor.h"   // nvim-auto-include
#include "gtest/gtest.h"

#include "ThorsMongo.h"
#include "test/Action.h"

#include <vector>

using ThorsAnvil::DB::Mongo::Action::KillCursors;


TEST(ThorsMongKillCursorsTest, KillCursors)
{
    KillCursors             killCursor{"collection1", "dbk", {}, {12}};

    std::string             output;
    output << ThorsAnvil::Serialize::bsonExporter(killCursor);

    using namespace std::string_literals;
    std::string expected = 
                "\x48\x00\x00\x00"
                    "\x02" "killCursors\x00"    "\x0C\x00\x00\x00" "collection1\x00"
                    "\x02" "$db\x00"            "\x04\x00\x00\x00" "dbk\x00"
                    "\x04" "cursors\x00"
                        "\x10\x00\x00\x00"
                            "\x12" "0\x00"  "\x0C\x00\x00\x00\x00\x00\x00\x00"
                        "\x00"
                    "\x00"s;

    EXPECT_EQ(expected, output);
}


