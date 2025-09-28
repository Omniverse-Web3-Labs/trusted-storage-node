#include <gtest/gtest.h>
#include "app/plot/Plot.h"

TEST(Plot_App, ChangePlot) {
	omni::Plot* plot = omni::Plot::get_instance();
	EXPECT_NE(plot, nullptr);
	OmniStatus omni_status = plot->do_plot(0);
	EXPECT_EQ(omni_status, OmniStatus::OMNI_SUCCESS);
}