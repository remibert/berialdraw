#include "pybind/pyberialdraw.hpp"

void bind_tree_file(py::module_& m)
{
	py::class_<berialdraw::TreeFile, berialdraw::TreeGrid,
		std::unique_ptr<berialdraw::TreeFile, py::nodelete>>(m, "TreeFile")
		.def(py::init<berialdraw::Widget*>(),
			py::return_value_policy::reference_internal,
			py::keep_alive<1, 2>())
		.def("configure",
			[](berialdraw::TreeFile& self, const std::string& directory, bool show_files,
				bool show_hidden_files, const std::string& file_filter)
			{
				return self.configure(berialdraw::String(directory.c_str()), show_files, show_hidden_files,
					berialdraw::String(file_filter.c_str()));
			},
			py::arg("directory"),
			py::arg("show_files") = true,
			py::arg("show_hidden_files") = false,
			py::arg("file_filter") = "*",
			"Set the root directory and listing options, then rebuild the tree.")
		.def_property("directory",
			[](const berialdraw::TreeFile& self)
			{
				return std::string(self.directory().c_str());
			},
			[](berialdraw::TreeFile& self, const std::string& directory)
			{
				if (!self.directory(berialdraw::String(directory.c_str())))
				{
					throw py::value_error("directory must name an existing folder");
				}
			})
		.def_property("show_files",
			[](const berialdraw::TreeFile& self) { return self.show_files(); },
			[](berialdraw::TreeFile& self, bool show) { self.show_files(show); })
		.def_property("show_hidden_files",
			[](const berialdraw::TreeFile& self) { return self.show_hidden_files(); },
			[](berialdraw::TreeFile& self, bool show) { self.show_hidden_files(show); })
		.def_property("file_filter",
			[](const berialdraw::TreeFile& self)
			{
				return std::string(self.file_filter().c_str());
			},
			[](berialdraw::TreeFile& self, const std::string& patterns)
			{
				self.file_filter(berialdraw::String(patterns.c_str()));
			})
		.def("refresh", &berialdraw::TreeFile::refresh)
		.def_property_readonly("entry_count", &berialdraw::TreeFile::entry_count)
		.def("entry",
			[](const berialdraw::TreeFile& self, uint64_t node_id) -> py::object
			{
				berialdraw::String path;
				bool is_directory = false;
				if (!self.entry(node_id, path, is_directory))
				{
					return py::none();
				}
				return py::make_tuple(std::string(path.c_str()), is_directory);
			},
			py::arg("node_id"),
			"Return (path, is_directory) for a node ID, or None if it is not indexed.");
}
