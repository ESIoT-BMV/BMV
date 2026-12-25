FROM alpine:latest

WORKDIR .

RUN apk --no-cache add ruby ruby-dev build-base git bash libatomic lcov gzip && \
    gem install rake bundler && \
    git clone --recurse-submodules https://github.com/ThrowTheSwitch/CMock.git && mv CMock cmock && \
    cd cmock && bundle install

WORKDIR src/test