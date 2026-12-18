## CircleCI integration

### Docker images

Most CI jobs run in the `buildpack-deps` docker images.
Their Dockerfiles are located in `scripts/docker/buildpack-deps/`.
The images are not built locally. They are built, tested and pushed by the `buildpack-deps` GitHub workflow
whenever a PR changes one of the Dockerfiles. See `scripts/docker/buildpack-deps/README.md` for details.

The images are pushed to the GitHub Container Registry:

    ghcr.io/argotorg/solidity-buildpack-deps

Each image is tagged as `<variant>-<version>` (e.g. `ubuntu2604-1`, `ubuntu2604.clang-1`, `ubuntu2604.arm-1`, `emscripten-28`),
where the variant is the suffix of the Dockerfile name and the version is the value of `LABEL version` in that Dockerfile.
The available tags are listed at https://github.com/argotorg/solidity/pkgs/container/solidity-buildpack-deps

The images used by CircleCI are stored in [pipeline parameters](https://circleci.com/docs/pipeline-variables/#pipeline-parameters-in-configuration)
called `<image-desc>-docker-image` (e.g. `ubuntu-2604-docker-image`) in `.circleci/config.yml`.
Each parameter refers to its image by digest, with the corresponding tag given in the comment above it.
After a new image has been pushed, the workflow posts its tag and digest in a comment on the PR.
Please update both the digest and the comment of the corresponding parameter, otherwise CircleCI will keep using the old image.

### Testing docker images locally

```sh
cd solidity
# Mounts your local solidity directory in docker container for testing
docker run -v `pwd`:/src/solidity -ti ghcr.io/argotorg/solidity-buildpack-deps:ubuntu2604-<version> /bin/bash
cd /src/solidity
<commands_to_test_build_with_new_docker_image>
```
