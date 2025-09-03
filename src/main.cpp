// Entry point relocated under src/; framework implementation in src/*
// subdirectories.
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "BarChart.h"
#include "DataVisualizationRendererFactory2.h"
#include "DataVisualizationRendererFactorySingleton.h"
#include "Graph.h"
#include "GraphRenderer.h"
#include "LayoutCircular.h"
#include "LayoutXY.h"
#include "LineChart.h"
#include "PieChart.h"
#include "PropertyChanged.h"
#include "ScatterPlot.h"
#include "data/DataSet.h"

// Marked maybe_unused via forward declaration for portability with some compilers
[[maybe_unused]] static void eventTest();

// Simple test demonstrating event bubbling and role swapping
static void eventTest() {
  using namespace std;

  // 1) Build DataSet: totalSales2024
  auto totalSales2024 = make_shared<DataSet>();
  vector<double> months{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
  // Generally increasing sales with a couple of dips
  vector<double> sales{1000, 1050, 1100, 1080, 1150, 1200,
                       1180, 1300, 1350, 1400, 1450, 1500};
  // Returns ~5% of sales with slight variation
  vector<double> returns;
  returns.reserve(sales.size());
  for (size_t i = 0; i < sales.size(); ++i) {
    double factor =
        0.05 *
        (0.90 + 0.02 * (static_cast<double>(i % 5))); // 0.90 .. 0.98 multiplier
    returns.push_back(sales[i] * factor);
  }
  totalSales2024->addColumn("Month", months);
  totalSales2024->addColumn("Sales", sales);
  totalSales2024->addColumn("Returns", returns);

  // 2) Create Graph with LayoutXY, BarChart (Sales), LineChart (Returns)
  auto graph = make_shared<Graph>();
  auto layoutXY = make_shared<LayoutXY>();
  auto barChart = make_shared<BarChart>();
  auto lineChart = make_shared<LineChart>();
  barChart->category.setColumnName("Month");
  barChart->response.setColumnName("Sales");
  lineChart->category.setColumnName("Month");
  lineChart->response.setColumnName("Returns");
  layoutXY->addVisualization(barChart);
  layoutXY->addVisualization(lineChart);
  graph->setLayout(layoutXY);
  graph->setDataSet(totalSales2024);

  // 3) Listen for any property changes bubbling to Graph
  auto graphChangeConn =
      graph->onChanged.connectScoped([](const PropertyChanged &evt) {
        // Build a readable bubble chain: Graph(layout) <-
        // LayoutXY(visualizations) <- BarChart(response) <- DataRole(name)
        std::vector<std::pair<std::string, std::string>> chain;
        const PropertyChanged *p = &evt;
        while (p) {
          chain.emplace_back(p->sourceType, p->propertyName);
          p = p->cause ? p->cause.get() : nullptr;
        }
        // Print from top-level to root cause with arrows
        std::cout << "[Graph onChanged Event] bubble: ";
        for (size_t i = 0; i < chain.size(); ++i) {
          const auto &item = chain[i];
          std::cout << item.first << "(" << item.second << ")";
          if (i + 1 < chain.size())
            std::cout << " <- ";
        }
        std::cout << std::endl;
      });
  (void)graphChangeConn; // keep alive, silence unused warning

  // 4) Render initial configuration
  std::cout << std::endl
            << "== (1) eventTest: initial render (Bar:Sales, Line:Returns) =="
            << std::endl;
  GraphRenderer(graph).render();

  // 5) Swap responses: Bar->Returns, Line->Sales
  std::cout
      << std::endl
      << "== (2) eventTest: swaping responses (Bar:Returns, Line:Sales) =="
      << std::endl
      << std::endl;
  barChart->response.setColumnName("Returns");
  lineChart->response.setColumnName("Sales");

  // 6) Render after swap
  std::cout << std::endl
            << "== (3) eventTest: after swap (Bar:Returns, Line:Sales) =="
            << std::endl;
  GraphRenderer(graph).render();
}

static std::shared_ptr<DataSet> createSalesDataSet() {
  using namespace std;

  static const auto cachedDataSet = []() -> std::shared_ptr<DataSet> {
    auto dataSet = std::make_shared<DataSet>();

    dataSet->addColumn(
        "Months", std::vector<std::string>{"January", "February", "March"});
    dataSet->addColumn("Revenue", std::vector<double>{1000, 1200, 1100});
    dataSet->addColumn("Profit", std::vector<double>{200, 300, 250});
    dataSet->addColumn("XValues", std::vector<double>{1, 2, 3});
    dataSet->addColumn("YValues", std::vector<double>{4, 5, 6});
    dataSet->addColumn(
        "Categories", std::vector<std::string>{"Apples", "Oranges", "Bananas"});
    dataSet->addColumn("Sales", std::vector<double>{300, 400, 350});
    return dataSet;
  }();
  return cachedDataSet;
}

[[maybe_unused]] static void simplePieChartTest();
static void simplePieChartTest() {
  auto dataSet = createSalesDataSet();

  auto pieGraph = std::make_shared<Graph>();
  pieGraph->setDataSet(dataSet);

  auto layoutCircular = std::make_shared<LayoutCircular>();
  auto pieChart = std::make_shared<PieChart>();
  pieChart->category.setColumnName("Categories");
  pieChart->response.setColumnName("Sales");
  layoutCircular->addVisualization(pieChart);

  pieGraph->setLayout(layoutCircular);
  GraphRenderer(pieGraph).render();
}

[[maybe_unused]] static void simpleBarChartTest();
static void simpleBarChartTest() {
  auto dataSet = createSalesDataSet();

  // BarChart
  auto graph = std::make_shared<Graph>();
  graph->setDataSet(dataSet);

  auto layoutXY = std::make_shared<LayoutXY>();

  auto barChart = std::make_shared<BarChart>();
  barChart->category.setColumnName("Months");
  barChart->response.setColumnName("Revenue");
  layoutXY->addVisualization(barChart);

  graph->setLayout(layoutXY);
  GraphRenderer(graph).render();
}

[[maybe_unused]] static void simpleLineChartTest();
static void simpleLineChartTest() {
  auto dataSet = createSalesDataSet();

  // LineChart
  auto graph = std::make_shared<Graph>();
  graph->setDataSet(dataSet);

  auto layoutXY = std::make_shared<LayoutXY>();

  auto lineChart = std::make_shared<LineChart>();
  lineChart->category.setColumnName("Months");
  lineChart->response.setColumnName("Profit");
  layoutXY->addVisualization(lineChart);

  graph->setLayout(layoutXY);
  GraphRenderer(graph).render();
}

[[maybe_unused]] static void simpleScatterPlotTest();
static void simpleScatterPlotTest() {
  auto dataSet = createSalesDataSet();

  // ScatterPlot
  auto graph = std::make_shared<Graph>();
  graph->setDataSet(dataSet);

  auto layoutXY = std::make_shared<LayoutXY>();

  auto scatterPlot = std::make_shared<ScatterPlot>();
  scatterPlot->x.setColumnName("XValues");
  scatterPlot->y.setColumnName("YValues");
  layoutXY->addVisualization(scatterPlot);

  graph->setLayout(layoutXY);
  GraphRenderer(graph).render();
}

// Marked maybe_unused via forward declaration for portability with some
// compilers
[[maybe_unused]] static void vizTest();

// vizTest: Smoke test showcasing various visualization combinations.
// - Exercises BarChart, LineChart, ScatterPlot in LayoutXY and PieChart in
// LayoutCircular.
// - Uses a small in-memory DataSet to print console output via the renderers.
static void vizTest() {
  using namespace std;

  auto dataSet = createSalesDataSet();

  simplePieChartTest();
  simpleBarChartTest();
  simpleLineChartTest();
  simpleScatterPlotTest();

  // ScatterPlot (string)
  {
    auto graph = std::make_shared<Graph>();
    graph->setDataSet(dataSet);

    auto layoutXY = std::make_shared<LayoutXY>();

    auto scatterPlot = std::make_shared<ScatterPlot>();
    scatterPlot->x.setColumnName("Months");
    scatterPlot->y.setColumnName("Categories");
    layoutXY->addVisualization(scatterPlot);

    graph->setLayout(layoutXY);
    GraphRenderer(graph).render();
  }

  // BarLineChart
  {
    auto graph = std::make_shared<Graph>();
    graph->setDataSet(dataSet);

    auto layoutXY = std::make_shared<LayoutXY>();

    auto barChart = std::make_shared<BarChart>();
    barChart->category.setColumnName("Months");
    barChart->response.setColumnName("Revenue");
    layoutXY->addVisualization(barChart);

    auto lineChart = std::make_shared<LineChart>();
    lineChart->category.setColumnName("Months");
    lineChart->response.setColumnName("Profit");
    layoutXY->addVisualization(lineChart);

    graph->setLayout(layoutXY);
    GraphRenderer(graph).render();
  }

  // BarScatterChart
  {
    auto graph = std::make_shared<Graph>();
    graph->setDataSet(dataSet);

    auto layoutXY = std::make_shared<LayoutXY>();

    auto barChart = std::make_shared<BarChart>();
    barChart->category.setColumnName("Months");
    barChart->response.setColumnName("Revenue");
    layoutXY->addVisualization(barChart);

    auto scatterPlot = std::make_shared<ScatterPlot>();
    scatterPlot->x.setColumnName("XValues");
    scatterPlot->y.setColumnName("YValues");
    layoutXY->addVisualization(scatterPlot);

    graph->setLayout(layoutXY);
    GraphRenderer(graph).render();
  }

  // ScatterBarChart
  {
    auto graph = std::make_shared<Graph>();
    graph->setDataSet(dataSet);

    auto layoutXY = std::make_shared<LayoutXY>();

    auto scatterPlot = std::make_shared<ScatterPlot>();
    scatterPlot->x.setColumnName("XValues");
    scatterPlot->y.setColumnName("YValues");
    layoutXY->addVisualization(scatterPlot);

    auto barChart = std::make_shared<BarChart>();
    barChart->category.setColumnName("Months");
    barChart->response.setColumnName("Revenue");
    layoutXY->addVisualization(barChart);

    graph->setLayout(layoutXY);
    GraphRenderer(graph).render();
  }

  // BarLineScatterChart
  {
    auto graph = std::make_shared<Graph>();
    {
      graph->setDataSet(dataSet);

      auto layoutXY = std::make_shared<LayoutXY>();

      auto barChart = std::make_shared<BarChart>();
      barChart->category.setColumnName("Months");
      barChart->response.setColumnName("Revenue");
      layoutXY->addVisualization(barChart);

      auto lineChart = std::make_shared<LineChart>();
      lineChart->category.setColumnName("Months");
      lineChart->response.setColumnName("Profit");
      layoutXY->addVisualization(lineChart);

      auto scatterPlot = std::make_shared<ScatterPlot>();
      scatterPlot->x.setColumnName("XValues");
      scatterPlot->y.setColumnName("YValues");
      layoutXY->addVisualization(scatterPlot);

      graph->setLayout(layoutXY);
      GraphRenderer(graph).render();
    }

    // Now use different renderer
    DataVisualizationRendererFactorySingleton::getInstance().setFactory(
        make_unique<DataVisualizationRendererFactory2>());
    std::cout << std::endl << "After switching factory:" << std::endl;
    GraphRenderer(graph).render();
  }

  // BarChart - Note: Still using DataVisualizationRendererFactory2
  simpleBarChartTest();
}

int main() {

  // Run the vix test
  vizTest();

  // Run the event with role-swap test
  eventTest();

  return 0;
}
