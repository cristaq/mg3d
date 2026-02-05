#pragma once

#include "Mesh.h"
#include <string>
#include <vector>


// Simple mesh file format exporter/importer
class MeshExporter {
public:
  // Export mesh to custom .mesh file
  static bool ExportToFile(const std::string &filepath,
                           const std::vector<Vertex> &vertices,
                           const std::vector<unsigned int> &indices);

  // Import mesh from custom .mesh file
  static bool ImportFromFile(const std::string &filepath,
                             std::vector<Vertex> &vertices,
                             std::vector<unsigned int> &indices);
};
