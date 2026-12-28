// The published header has no include guard on purpose: BOOST_ASSERT can be defined anew for each user.
#undef BOOST_ASSERT

// The game has no texts of assertions, so they were off (BOOST_DISABLE_ASSERTS or NDEBUG).
#define BOOST_ASSERT(expr) ((void)0)
