#include "file-service.hpp"
#include "macos/spotlight-file-indexer.hpp"
#include "macos/spotlight-recent-files-provider.hpp"

namespace fs = std::filesystem;

AbstractFileIndexer *FileService::indexer() const { return m_indexer.get(); }

AbstractRecentFilesProvider *FileService::recentFiles() const { return m_recentFiles.get(); }

QFuture<std::vector<IndexerFileResult>> FileService::queryAsync(std::string_view query,
                                                                const IndexerQueryParams &params) {
  return m_indexer->queryAsync(query, params);
}

void FileService::rebuildIndex() { m_indexer->rebuildIndex(); }

QFuture<std::vector<fs::path>> FileService::recentFilesAsync(const RecentFilesParams &params) {
  return m_recentFiles->listAsync(params);
}

void FileService::recordAccess(const fs::path &path) { m_recentFiles->recordAccess(path); }

void FileService::preferencesChanged(const FilePreferences &preferences) {
  m_indexer->preferencesChanged(preferences);
}

bool FileService::isAvailable() const { return m_indexer->isAvailable(); }

FileService::FileService() {
  m_indexer = std::make_unique<SpotlightFileIndexer>();
  m_recentFiles = std::make_unique<SpotlightRecentFilesProvider>();
}
