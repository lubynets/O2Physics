// Copyright 2019-2020 CERN and copyright holders of ALICE O2.
// See https://alice-o2.web.cern.ch/copyright for details of the copyright holders.
// All rights not expressly granted are reserved.
//
// This software is distributed under the terms of the GNU General Public
// License v3 (GPL Version 3), copied verbatim in the file "COPYING".
//
// In applying this license CERN does not waive the privileges and immunities
// granted to it by virtue of its status as an Intergovernmental Organization
// or submit itself to any jurisdiction.
///
/// \brief This task is an empty skeleton that fills a simple eta histogram.
///        it is meant to be a blank page for further developments.
/// \author everyone

#include <Framework/AnalysisDataModel.h>
#include <Framework/AnalysisTask.h>
#include <Framework/HistogramRegistry.h>
#include <Framework/HistogramSpec.h>
#include <Framework/InitContext.h>
#include <Framework/OutputObjHeader.h>
#include <Framework/runDataProcessing.h>

#include <iostream>

using namespace o2;
using namespace o2::framework;

namespace o2::aod
{
namespace my_example_task
{
DECLARE_SOA_COLUMN(TPCNClsFindable, tPCNClsFindable, int);
DECLARE_SOA_COLUMN(TPCNClsFindableMinusFound, tPCNClsFindableMinusFound, int);
DECLARE_SOA_COLUMN(TPCNClsFindableMinusCrossedRows, tPCNClsFindableMinusCrossedRows, int);
DECLARE_SOA_COLUMN(TPCNClsFindableMinusPID, tPCNClsFindableMinusPID, int);
DECLARE_SOA_COLUMN(TPCNClsFound, tPCNClsFound, int);
DECLARE_SOA_COLUMN(TPCNClsCrossedRows, tPCNClsCrossedRows, int);
DECLARE_SOA_COLUMN(TPCNClsPID, tPCNClsPID, int);
} // my_example_task
DECLARE_SOA_TABLE(MyExampleTable, "AOD", "MYEXAMPLETABLE",
                  my_example_task::TPCNClsFindable,
                  my_example_task::TPCNClsFindableMinusFound,
                  my_example_task::TPCNClsFindableMinusCrossedRows,
                  my_example_task::TPCNClsFindableMinusPID,
                  my_example_task::TPCNClsFound,
                  my_example_task::TPCNClsCrossedRows,
                  my_example_task::TPCNClsPID

);

} // namespace o2::aod

struct myExampleTask {

  Produces<o2::aod::MyExampleTable> myExampleTable;

  void init(InitContext const&)
  {

  }

  bool isAbnormalNcl(const int nCl)
  {
    return nCl < 0 || nCl > 152;
  }

  void process(soa::Join<aod::TracksIU, aod::TracksExtra> const& tracks)
  {
    for (auto& track : tracks) {
      const int tpcNClsFindable = static_cast<int>(track.tpcNClsFindable());
      const int tpcNClsFindableMinusFound = static_cast<int>(track.tpcNClsFindableMinusFound());
      const int tpcNClsFindableMinusCrossedRows = static_cast<int>(track.tpcNClsFindableMinusCrossedRows());
      const int tpcNClsFound = static_cast<int>(track.tpcNClsFound());
      const int tpcNClsPID = static_cast<int>(track.tpcNClsPID());
      const int tpcNClsCrossedRows = static_cast<int>(track.tpcNClsCrossedRows());
      const int tpcNClsFindableMinusPID = static_cast<int>(track.tpcNClsFindableMinusPID());

      if (isAbnormalNcl(tpcNClsFindable) ||
          isAbnormalNcl(tpcNClsFindableMinusFound) ||
          isAbnormalNcl(tpcNClsFindableMinusCrossedRows) ||
          isAbnormalNcl(tpcNClsFound) ||
          isAbnormalNcl(tpcNClsCrossedRows) ||
          isAbnormalNcl(tpcNClsPID) ||
          isAbnormalNcl(tpcNClsFindableMinusPID)) {

        myExampleTable(tpcNClsFindable,
                       tpcNClsFindableMinusFound,
                       tpcNClsFindableMinusCrossedRows,
                       tpcNClsFindableMinusPID,
                       tpcNClsFound,
                       tpcNClsCrossedRows,
                       tpcNClsPID
                       );
      }
    }
  }
};

WorkflowSpec defineDataProcessing(ConfigContext const& cfgc)
{
  return WorkflowSpec{
    adaptAnalysisTask<myExampleTask>(cfgc)};
}
