#include <gtest/gtest.h>
#include <iostream>

class QuietListener : public testing::EmptyTestEventListener {
public:
    void OnTestPartResult(const testing::TestPartResult&) override {
    }
};

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);

    testing::TestEventListeners& listeners =
        testing::UnitTest::GetInstance()->listeners();
    delete listeners.Release(listeners.default_result_printer());

    listeners.Append(new QuietListener);

    int result = RUN_ALL_TESTS();
    if (result != 0) {
        const testing::UnitTest& unit = *testing::UnitTest::GetInstance();
        for (int i = 0; i < unit.total_test_suite_count(); ++i) {
            const testing::TestSuite* suite = unit.GetTestSuite(i);
            for (int j = 0; j < suite->total_test_count(); ++j) {
                const testing::TestInfo* info = suite->GetTestInfo(j);
                if (info->result()->Failed()) {
                    std::cerr << suite->name() << "." << info->name() << " FAILED\n";
                    for (int k = 0; k < info->result()->total_part_count(); ++k) {
                        const testing::TestPartResult& part = info->result()->GetTestPartResult(k);
                        if (part.failed()) {
                            std::cerr << "  " << part.file_name() << ":" << part.line_number()
                                      << " " << part.message() << "\n";
                        }
                    }
                }
            }
        }
    }
    return result;
}
