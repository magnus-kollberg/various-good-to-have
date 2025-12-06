# Common data models

Protobuf message definitions used between embedded devices and IoT.

## Getting started

```sh
make bootstrap
make protobuf
```

## Release procedure

```sh
make get_latest_tag
make release tag=<vx.x.x> msg="some msg"
```

## Go package manager

To make the Go package manager work with our generated models, we unfortunately need to check in the compiled `x.pb.go` files. This will allow for fast and easy cross-compiling.

To setup the package manager to fetch from private packages. Generate a [Personal Access Token](https://docs.gitlab.com/ee/user/profile/personal_access_tokens.html) with `read_repository` rights for your gitlab account, then pipe this one to the end of your `~/.netrc` file.

```sh
echo "machine gitlab.com login <YOUR_EMAIL_ADDRESS> password <YOUR_ACCESS_TOKEN>" >> ~/.netrc
export GOPRIVATE="gitlab.com/svensson" && go get gitlab.com/svensson/common/common-device-data-models.git@<GIT-REF>
```
