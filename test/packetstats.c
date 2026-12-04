// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL

#include <munit.h>

#include <chiaki/packetstats.h>

#define WINDOW_SIZE 100
// Enough windows for the 16-bit sequence number to wrap more than once.
#define WINDOW_COUNT 1500

static MunitResult test_packet_stats_seq_wrap(const MunitParameter params[], void *test_user)
{
	ChiakiPacketStats stats;
	ChiakiErrorCode err = chiaki_packet_stats_init(&stats);
	munit_assert_int(err, ==, CHIAKI_ERR_SUCCESS);

	ChiakiSeqNum16 seq_num = 1;
	for(size_t window = 0; window < WINDOW_COUNT; window++)
	{
		for(size_t i = 0; i < WINDOW_SIZE; i++)
			chiaki_packet_stats_push_seq(&stats, seq_num++);

		uint64_t received;
		uint64_t lost;
		chiaki_packet_stats_get(&stats, true, &received, &lost);
		munit_assert_uint64(received, ==, WINDOW_SIZE);
		munit_assert_uint64(lost, ==, 0);
	}

	chiaki_packet_stats_fini(&stats);
	return MUNIT_OK;
}

static MunitResult test_packet_stats_seq_loss_wrap(const MunitParameter params[], void *test_user)
{
	ChiakiPacketStats stats;
	ChiakiErrorCode err = chiaki_packet_stats_init(&stats);
	munit_assert_int(err, ==, CHIAKI_ERR_SUCCESS);

	ChiakiSeqNum16 seq_num = 1;
	for(size_t window = 0; window < WINDOW_COUNT; window++)
	{
		// The first sequence number of every window is lost.
		seq_num++;
		for(size_t i = 1; i < WINDOW_SIZE; i++)
			chiaki_packet_stats_push_seq(&stats, seq_num++);

		uint64_t received;
		uint64_t lost;
		chiaki_packet_stats_get(&stats, true, &received, &lost);
		munit_assert_uint64(received, ==, WINDOW_SIZE - 1);
		munit_assert_uint64(lost, ==, 1);
	}

	chiaki_packet_stats_fini(&stats);
	return MUNIT_OK;
}

static MunitResult test_packet_stats_seq_from_zero(const MunitParameter params[], void *test_user)
{
	ChiakiPacketStats stats;
	ChiakiErrorCode err = chiaki_packet_stats_init(&stats);
	munit_assert_int(err, ==, CHIAKI_ERR_SUCCESS);

	// Sequence number 0 is the initial maximum, so it counts as received
	// without extending the range. This must not be reported as loss.
	for(ChiakiSeqNum16 seq_num = 0; seq_num < WINDOW_SIZE; seq_num++)
		chiaki_packet_stats_push_seq(&stats, seq_num);

	uint64_t received;
	uint64_t lost;
	chiaki_packet_stats_get(&stats, true, &received, &lost);
	munit_assert_uint64(received, ==, WINDOW_SIZE);
	munit_assert_uint64(lost, ==, 0);

	chiaki_packet_stats_fini(&stats);
	return MUNIT_OK;
}

MunitTest tests_packet_stats[] = {
	{
		"/seq_wrap",
		test_packet_stats_seq_wrap,
		NULL,
		NULL,
		MUNIT_TEST_OPTION_NONE,
		NULL
	},
	{
		"/seq_loss_wrap",
		test_packet_stats_seq_loss_wrap,
		NULL,
		NULL,
		MUNIT_TEST_OPTION_NONE,
		NULL
	},
	{
		"/seq_from_zero",
		test_packet_stats_seq_from_zero,
		NULL,
		NULL,
		MUNIT_TEST_OPTION_NONE,
		NULL
	},
	{ NULL, NULL, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL }
};
