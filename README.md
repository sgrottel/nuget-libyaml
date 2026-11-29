# libYAML Nuget

![Logo](res/logo.png)

Scripting provided to build a nuget for libYAML as static library.

* Source repository: https://github.com/yaml/libyaml
* Project home page: https://go.grottel.net/nuget/libYAML
* Package script repository: https://bitbucket.org/sgrottel_nuget/libyaml-nuget

## Update

* Edit `.\libyaml_reference.ps1` for an update of the source files.
* Create a pull-request with your change. Let the pipelines run to completion, and get it reviewed.
* After merged, wait for the pipelines to complete on the new main branch commit.
  - [![MSBuild](https://github.com/sgrottel/nuget-libyaml/actions/workflows/build.yml/badge.svg)](https://github.com/sgrottel/nuget-libyaml/actions/workflows/build.yml)
* Download the nuget package from the pipeline artifacts and test the new package with your applications.
* If you are satisfied with the results, publish the nupkg to your nuget stream.
