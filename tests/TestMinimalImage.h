#include "TestSuite.h"

void TestMinimalImageOfSingleInvolution();
void TestMinimalImageOfSingleInvolutionWithGroupElementFinder();
void TestPermutationFinder();
void TestGetInvolutionStructure();
void TestGetInvolutionStabiliser();
void TestIsMinimalCheckOfinvolutionSetBasicExamples();
void TestIsMinimalCheckOfinvolutionSetMediumExamples();
void TestIsMinimalCheckOfinvolutionSetMatchesNaiveAlgorithmResult();
void TestGetInvolutionStabiliserGenerators();
void TestGetInvolutionStabiliserGeneratorsGeneratesCorrectSet();
void TestGetInvolutionStabiliserGeneratorsFromOvergroupGenerators();

class TestMinimalImage : public TestSuite {
public:
    TestMinimalImage() {
        AddToTestSuite(TestPermutationFinder);
        AddToTestSuite(TestMinimalImageOfSingleInvolution);
        AddToTestSuite(TestMinimalImageOfSingleInvolutionWithGroupElementFinder);
        AddToTestSuite(TestGetInvolutionStructure);
        AddToTestSuite(TestGetInvolutionStabiliser);
        AddToTestSuite(TestIsMinimalCheckOfinvolutionSetBasicExamples);
        AddToTestSuite(TestIsMinimalCheckOfinvolutionSetMediumExamples);
        AddToTestSuite(TestIsMinimalCheckOfinvolutionSetMatchesNaiveAlgorithmResult);
        AddToTestSuite(TestGetInvolutionStabiliserGenerators);
        AddToTestSuite(TestGetInvolutionStabiliserGeneratorsGeneratesCorrectSet);
        AddToTestSuite(TestGetInvolutionStabiliserGeneratorsFromOvergroupGenerators);
    }
};