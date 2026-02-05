#include "MeshExporter.h"
#include <fstream>
#include <iostream>
#include <sstream> // Added for istringstream

// Simple text mesh file format:
// # Comment
// vertices N
// indices M
// v x y z nx ny nz u v   (vertex: position, normal, texcoord)
// i i1 i2 i3             (triangle indices)

bool MeshExporter::ExportToFile(const std::string &filepath,
                                const std::vector<Vertex> &vertices,
                                const std::vector<unsigned int> &indices) {
  std::ofstream file(filepath);
  if (!file.is_open()) {
    std::cerr << "Failed to open file for writing: " << filepath << std::endl;
    return false;
  }

  // Write header
  file << "# Simple Mesh Format\n";
  file << "vertices " << vertices.size() << "\n";
  file << "indices " << indices.size() << "\n";
  file << "\n";

  // Write vertices (position, normal, texcoord)
  file << "# Vertices: x y z nx ny nz u v\n";
  for (const auto &vertex : vertices) {
    file << "v " << vertex.Position.x << " " << vertex.Position.y << " "
         << vertex.Position.z << " " << vertex.Normal.x << " "
         << vertex.Normal.y << " " << vertex.Normal.z << " "
         << vertex.TexCoords.x << " " << vertex.TexCoords.y << "\n";
  }

  file << "\n";

  // Write indices (groups of 3 for triangles)
  file << "# Indices: i1 i2 i3 (triangles)\n";
  for (size_t i = 0; i < indices.size(); i += 3) {
    file << "i " << indices[i] << " " << indices[i + 1] << " " << indices[i + 2]
         << "\n";
  }

  file.close();

  std::cout << "Exported mesh to " << filepath << std::endl;
  std::cout << "  Vertices: " << vertices.size() << std::endl;
  std::cout << "  Indices: " << indices.size() << std::endl;

  return true;
}

bool MeshExporter::ImportFromFile(const std::string &filepath,
                                  std::vector<Vertex> &vertices,
                                  std::vector<unsigned int> &indices) {
  std::ifstream file(filepath);
  if (!file.is_open()) {
    std::cerr << "Failed to open file for reading: " << filepath << std::endl;
    return false;
  }

  vertices.clear();
  indices.clear();

  std::string line;
  while (std::getline(file, line)) {
    // Skip comments and empty lines
    if (line.empty() || line[0] == '#') {
      continue;
    }

    std::istringstream iss(line);
    std::string type;
    iss >> type;

    if (type == "vertices" || type == "indices") {
      // Skip header lines (we'll read data directly)
      continue;
    } else if (type == "v") {
      // Read vertex
      Vertex vertex;
      iss >> vertex.Position.x >> vertex.Position.y >> vertex.Position.z;
      iss >> vertex.Normal.x >> vertex.Normal.y >> vertex.Normal.z;
      iss >> vertex.TexCoords.x >> vertex.TexCoords.y;
      vertices.push_back(vertex);
    } else if (type == "i") {
      // Read indices (triangle)
      unsigned int i1, i2, i3;
      iss >> i1 >> i2 >> i3;
      indices.push_back(i1);
      indices.push_back(i2);
      indices.push_back(i3);
    }
  }

  file.close();

  std::cout << "Imported mesh from " << filepath << std::endl;
  std::cout << "  Vertices: " << vertices.size() << std::endl;
  std::cout << "  Indices: " << indices.size() << std::endl;

  return true;
}
